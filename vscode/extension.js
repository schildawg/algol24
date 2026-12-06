// Test Explorer support for Algol-24.
//
// Discovery is per test and running is per FILE, because the language has no
// per-test filter: 'algc --test X.a24' runs every test block X.a24 can reach
// and there is no way to ask for one.  So the run handler groups whatever was
// requested by file, runs each file once, and maps the report back onto the
// tree by name.  Asking for one test therefore fills in its whole file, which
// is honest -- those tests really did run -- rather than leaving siblings in
// whatever state a previous run left them.
//
// ⚠️ The oracle is the REPORT, not the exit status.  A file whose tests all
// pass exits 0 and one with a failure exits 70, but the status cannot say which
// test failed, and a file that fails to parse exits non-zero having run nothing
// at all.  Everything interesting is in the lines, which is why they are parsed
// rather than merely echoed.

const vscode = require('vscode');
const cp = require('child_process');
const fs = require('fs');
const os = require('os');
const path = require('path');

// ⚠️ BOTH reports are COLOURED, and identically -- the interpreter writes the
// codes Console.a24 defines and alg_test_run in algol.c spells the same bytes.
// Neither asks whether it is talking to a terminal, because the language has no
// way to ask, so the escapes are always present and every reader strips.  The
// PARSING here must: an unstripped '[ PASS ]' carries escapes around PASS and
// matches nothing.
//
// ⚠️ Stripping for the parse is not a reason to strip for the eye.  What is
// appended to the run goes to the Test Results panel, which is a terminal and
// renders the escapes, so the output keeps its colour and only the copy being
// matched against loses it.
const ANSI = /\x1B\[[0-9;]*m/g;

// The three lines that carry meaning.  Their wording is part of the observable
// surface both implementations must reproduce, so it is safe to match exactly.
const BANNER = /^\[INFO\] < (.+) >$/;
const RESULT = /^\[INFO\] Test: (.*?) \.+ \[ (PASS|FAIL) \]$/;
const FAILURE = /^\[ERROR\] (?:[^:]*: )?(.*)$/;

// ⚠️ 'test' is a context-sensitive identifier and not a keyword -- a variable
// may be called test -- so a block is only recognised where it opens a line and
// is followed by its quoted name.  Anchoring to the line start is also what
// keeps a commented-out '// test ...' out of the tree.
const TEST_BLOCK = /^[ \t]*test[ \t]*'((?:[^']|'')*)'/gim;

/** Turns a scanned test name back into the string the report will print. */
function unescapeName(raw) {
    return raw.replace(/''/g, "'");
}

/** The workspace folder holding the compiler, or undefined outside one. */
function rootOf(uri) {
    const folder = vscode.workspace.getWorkspaceFolder(uri);

    return folder ? folder.uri.fsPath : undefined;
}

/** An executable file at this path, or undefined. */
function executable(candidate) {
    try {
        fs.accessSync(candidate, fs.constants.X_OK);
        return fs.statSync(candidate).isFile() ? candidate : undefined;
    }
    catch {
        return undefined;
    }
}

/** The first executable of this stem on PATH, or undefined. */
function onPath(stem) {
    const names = process.platform === 'win32'
        ? [stem + '.exe', stem + '.cmd', stem]
        : [stem];

    for (const entry of (process.env.PATH || '').split(path.delimiter)) {
        if (!entry) continue;

        for (const name of names) {
            const found = executable(path.join(entry, name));
            if (found) return found;
        }
    }

    return undefined;
}

/**
 * One of the language's binaries for a workspace folder, or undefined.
 *
 * Three places, most explicit first:
 *
 *   1. the setting, which may say '${workspaceFolder}' or start with '~';
 *   2. the path inside the workspace where building one puts it, which is the
 *      language repository's own layout;
 *   3. the bare name on PATH, which is where a package manager puts it.
 *
 * The second used to be the only one, which is why the extension worked in the
 * compiler's own repository and nowhere else. It is kept, and kept ahead of
 * PATH, so that working ON the language still runs the copy just built rather
 * than the one installed.
 */
function toolFor(root, setting, local, stem) {
    const written = vscode.workspace.getConfiguration('algol24').get(setting);

    if (written) {
        let where = String(written).replace('${workspaceFolder}', root || '');

        if (where.startsWith('~')) where = path.join(os.homedir(), where.slice(1));

        return executable(path.resolve(root || '', where));
    }

    if (root) {
        const there = executable(path.join(root, ...local));
        if (there) return there;
    }

    return onPath(stem);
}

/** The tree-walking interpreter and the C back end, which are one binary. */
function compilerFor(root) {
    return toolFor(root, 'compilerPath', ['bootstrap', 'algc'], 'algc');
}

/**
 * The bytecode machine, which is a SECOND BINARY and not a mode of the first.
 *
 * ⚠️ Its absence is ordinary rather than exceptional, which is why nothing here
 * treats it as an error on its own. `algc` and `algvm` ship as two Homebrew
 * formulae, so someone who installed the compiler alone has no machine; and in
 * the language's own repository `vm/algvm` is git-ignored and built by
 * ./vm/build.sh, so a fresh clone has none either. A command therefore falls
 * back and says which processor it used, while a test profile NAMED for the
 * machine refuses rather than quietly running something else.
 */
function machineFor(root) {
    return toolFor(root, 'machinePath', ['vm', 'algvm'], 'algvm');
}

/** What to tell someone when no compiler was found. */
const NO_COMPILER =
    'No Algol-24 compiler found. Put algc on PATH, build one at '
  + 'bootstrap/algc in this workspace, or set algol24.compilerPath.';

/** What to tell someone when the machine was asked for and is not there. */
const NO_MACHINE =
    'No Algol-24 bytecode machine found. Put algvm on PATH (brew install '
  + 'algol24-vm), build one with ./vm/build.sh in this workspace, or set '
  + 'algol24.machinePath.';

function activate(context) {
    const controller = vscode.tests.createTestController('algol24', 'Algol-24');
    context.subscriptions.push(controller);

    // Every file item, by fsPath, so a report banner can be resolved back to
    // the tree.  ⚠️ The banner carries the file's NAME and not its path --
    // Console.TestFile trims it, so that a suite emitted from an absolute path
    // and interpreted from a relative one print the same line -- which means
    // the lookup here is by basename and has to cope with two files sharing
    // one, as compiler/Console.a24 and any other Console.a24 would.
    const files = new Map();

    async function discoverFile(uri) {
        const existing = files.get(uri.fsPath);
        if (existing) controller.items.delete(existing.id);

        let text;
        try {
            text = (await vscode.workspace.fs.readFile(uri)).toString();
        }
        catch {
            files.delete(uri.fsPath);
            return;
        }

        const names = [];
        for (const match of text.matchAll(TEST_BLOCK)) {
            const upto = text.slice(0, match.index).split('\n');
            names.push({ name: unescapeName(match[1]), line: upto.length - 1 });
        }

        if (names.length === 0) {
            files.delete(uri.fsPath);
            return;
        }

        const item = controller.createTestItem(uri.toString(), path.basename(uri.fsPath), uri);
        item.canResolveChildren = false;

        for (const { name, line } of names) {
            const test = controller.createTestItem(uri.toString() + '::' + name, name, uri);
            test.range = new vscode.Range(line, 0, line, 0);
            item.children.add(test);
        }

        controller.items.add(item);
        files.set(uri.fsPath, item);
    }

    async function discoverAll() {
        const found = await vscode.workspace.findFiles(
            '**/*.a24', '**/{node_modules,.build,build,out}/**');

        await Promise.all(found.map(discoverFile));
    }

    controller.resolveHandler = async item => {
        if (!item) await discoverAll();
    };

    const watcher = vscode.workspace.createFileSystemWatcher('**/*.a24');
    watcher.onDidCreate(discoverFile);
    watcher.onDidChange(discoverFile);
    watcher.onDidDelete(uri => {
        const item = files.get(uri.fsPath);
        if (item) controller.items.delete(item.id);
        files.delete(uri.fsPath);
    });
    context.subscriptions.push(watcher);

    /** Every file item that owns at least one of the requested tests. */
    function requestedFiles(request) {
        const wanted = new Map();

        const include = request.include ?? [...gather(controller.items)];
        for (const item of include) {
            const file = item.parent ?? item;
            if (request.exclude?.includes(item)) continue;

            const tests = wanted.get(file) ?? new Set();
            if (item.parent) tests.add(item);
            else for (const [, child] of item.children) tests.add(child);

            wanted.set(file, tests);
        }

        return wanted;
    }

    function* gather(collection) {
        for (const [, item] of collection) yield item;
    }

    /** One child process, resolving to everything it wrote and its status. */
    function run(command, args, cwd, token) {
        return new Promise(resolve => {
            const child = cp.spawn(command, args, { cwd });

            let text = '';
            child.stdout.on('data', chunk => { text += chunk; });
            child.stderr.on('data', chunk => { text += chunk; });

            token.onCancellationRequested(() => child.kill());

            child.on('error', error => resolve({ text: String(error.message), status: -1 }));
            child.on('close', status => resolve({ text, status }));
        });
    }

    /**
     * Emits, builds and returns a path to a binary, or the output of whichever
     * step failed.
     *
     * Three steps: emit C into a temporary directory, build, run.  '--compile'
     * copies algol.c and algol.h in beside the generated files itself, so the
     * emitted directory is self-contained and there is nothing to fetch.  This
     * used to copy the runtime out of the workspace's own bootstrap/, which was
     * redundant here and impossible in a workspace that has no bootstrap/.
     *
     * ⚠️ A failing step returns ITS OWN output rather than continuing.  A back
     * end refusal -- 'A call to Copy is not supported by the C back end yet.'
     * -- arrives from the emit step, and is the only thing worth showing.
     *
     * The caller owns the returned directory and must remove it.
     */
    async function build(algc, root, file, extra, token) {
        const out = fs.mkdtempSync(path.join(os.tmpdir(), 'algol24-vscode-'));

        const emitted = await run(
            algc, ['--compile', ...extra, '--out=' + out, file], root, token);
        if (emitted.status !== 0) return { out, failure: emitted };

        const binary = path.join(out, 'program');
        const sources = fs.readdirSync(out)
            .filter(name => name.endsWith('.c'))
            .map(name => path.join(out, name));

        const built = await run(
            process.env.CC || 'cc',
            ['-std=c11', '-O2', '-o', binary, ...sources], out, token);
        if (built.status !== 0) return { out, failure: built };

        return { out, binary };
    }

    /**
     * Runs one file's TESTS on one processor and reports what its report said.
     *
     * ⚠️ The report is the SAME TEXT from all three, character for character,
     * and the corpus compares it -- so one parser serves them and a processor
     * that drifted would be caught here as readily as there.  Every line comes
     * from compiler/TestReport, which the machine prints through as well.
     *
     * ⚠️ The working directory is not incidental.  A suite is interpreted and
     * run on the machine from the repository root, because that is where 'uses'
     * resolves from, and its COMPILED binary runs from the suite's own
     * directory, because a suite that touches files can tell the difference.
     */
    async function spawnRun(mode, tools, root, file, token) {
        if (mode === 'machine') return run(tools.algvm, ['--test', file], root, token);
        if (mode === 'interpreted') return run(tools.algc, ['--test', file], root, token);

        const { out, binary, failure } = await build(tools.algc, root, file, ['--test'], token);

        try {
            if (failure) return failure;
            return run(binary, [], path.dirname(file), token);
        }
        finally {
            fs.rmSync(out, { recursive: true, force: true });
        }
    }

    /**
     * Maps a report onto the tree.  Results are keyed by the banner's file name
     * and the test's own name, so a run of compiler/Main.a24 reports into
     * Scanner.a24 and Parser.a24 as readily as into itself -- which is the
     * point, since that is where most of the compiler's tests live.
     */
    function report(text, run, requested) {
        const lines = text.replace(ANSI, '').split('\n');
        const seen = new Set();

        let banner;
        for (let i = 0; i < lines.length; i++) {
            const line = lines[i].replace(/\r$/, '');

            const opened = BANNER.exec(line);
            if (opened) { banner = opened[1]; continue; }

            const result = RESULT.exec(line);
            if (!result) continue;

            const [, name, status] = result;
            const item = locate(banner, name);
            if (!item) continue;

            seen.add(item);

            if (status === 'PASS') { run.passed(item); continue; }

            // The message is the next [ERROR] line, printed directly under the
            // result.
            //
            // ⚠️ ALL THREE PROCESSORS PRINT ONE, and the claim that a compiled
            // run prints none was stale: every line of the report comes from
            // compiler/TestReport, and the three are byte-identical once the
            // color escapes are stripped -- measured over a passing test, a
            // failed assertion and an uncaught raise.  A missing one is still
            // tolerated rather than treated as a defect, because the FAIL is
            // the finding and the message is the explanation.
            const next = (lines[i + 1] ?? '').replace(/\r$/, '');
            const why = FAILURE.exec(next);

            run.failed(item, new vscode.TestMessage(why ? why[1] : 'Failed.'));
        }

        return seen;
    }

    function locate(banner, name) {
        if (!banner) return undefined;

        const candidates = [...files.values()].filter(
            item => path.basename(item.uri.fsPath) === path.basename(banner));

        for (const file of candidates) {
            const found = file.children.get(file.uri.toString() + '::' + name);
            if (found) return found;
        }

        return undefined;
    }

    function handler(mode) {
        return async (request, token) => {
            const run = controller.createTestRun(request);
            const wanted = requestedFiles(request);

            for (const [file, tests] of wanted) {
                if (token.isCancellationRequested) break;

                const root = rootOf(file.uri);
                if (!root) {
                    for (const test of tests) run.errored(test, new vscode.TestMessage(
                        'This file is not inside an open workspace folder.'));
                    continue;
                }

                // ⚠️ A PROFILE NAMED FOR A PROCESSOR RUNS THAT PROCESSOR, and
                // falling back would be the one thing this extension must not
                // do: the whole reason there are three profiles is that the
                // three must AGREE, so a Machine run that quietly used the
                // interpreter would report agreement it never measured.
                const tools = { algc: compilerFor(root) };
                let missing;

                if (mode === 'machine') {
                    tools.algvm = machineFor(root);
                    if (!tools.algvm) missing = NO_MACHINE;
                }
                else if (!tools.algc) missing = NO_COMPILER;

                if (missing) {
                    for (const test of tests)
                        run.errored(test, new vscode.TestMessage(missing));
                    continue;
                }

                for (const test of tests) run.started(test);

                const { text, status } = await spawnRun(
                    mode, tools, root, file.uri.fsPath, token);

                // ⚠️ Appended WITH its escapes.  The Test Results panel is a
                // terminal and renders ANSI, so this is where the colour the
                // report carries survives to be seen -- green PASS, red FAIL,
                // and the red tag on the message under it.  Only the parse
                // below strips, and it strips a copy.
                //
                // ⚠️ CRLF, though.  Bare '\n' leaves the terminal's cursor in
                // the column it was in, so every line after the first starts
                // where the last one ended.
                run.appendOutput(text.replace(/\r?\n/g, '\r\n'));

                const seen = report(text, run, tests);

                // ⚠️ A test that ran and was not reported is an ERROR, not a
                // pass.  Every suite in tests/conformance that the C back end
                // refuses lands here -- 'A call to Copy is not supported by the
                // C back end yet' -- and so does any file that fails to parse:
                // the process exits non-zero having printed no result lines,
                // and the reason is the only thing worth showing.
                for (const test of tests) {
                    if (seen.has(test)) continue;

                    if (status === 0) run.skipped(test);
                    else run.errored(test, new vscode.TestMessage(
                        firstProblem(text) ?? 'Did not run; exit status ' + status + '.'));
                }
            }

            run.end();
        };
    }

    /** The first line that explains a run which produced no results. */
    function firstProblem(text) {
        for (const line of text.replace(ANSI, '').split('\n')) {
            const trimmed = line.replace(/\r$/, '');
            if (trimmed.startsWith('Uncaught:')) return trimmed;
            if (trimmed.startsWith('[ERROR]')) return trimmed.replace(/^\[ERROR\] /, '');
        }

        return undefined;
    }

    // ---------------------------------------------------------- running a program --
    //
    // The Test Explorer runs test blocks; this runs the program itself, which
    // is the other half of what algc does and the thing '--test' deliberately
    // skips [TST-003].
    //
    // ⚠️ A PSEUDOTERMINAL rather than an output channel, for two reasons that
    // are both about this language specifically.  Its output is COLOURED
    // unconditionally -- Console.a24 writes the escapes without asking whether
    // anything is listening, because the language has no way to ask -- and an
    // output channel renders them as gibberish.  And the EXIT STATUS is
    // specified behaviour: 0 for a program that reached the end of its
    // statements [INI-005], 70 for every failure whichever phase reported it
    // [INI-006].  A terminal can show both; a channel shows neither.

    /** The terminal all runs share, recreated when the user closes it. */
    let terminal;
    let writer;
    let cancel;

    function openTerminal() {
        if (terminal) return terminal;

        writer = new vscode.EventEmitter();
        const closed = new vscode.EventEmitter();

        terminal = vscode.window.createTerminal({
            name: 'Algol-24',
            pty: {
                onDidWrite: writer.event,
                onDidClose: closed.event,
                open: () => {},
                // ⚠️ Closing the panel kills whatever is running.  A program
                // with a loop that does not end would otherwise keep a child
                // alive with nothing left to show its output.
                close: () => { if (cancel) cancel(); terminal = undefined; },
            },
        });

        return terminal;
    }

    /** ⚠️ Every write is CRLF: a bare newline leaves the cursor in its column. */
    function write(text) {
        writer.fire(text.replace(/\r?\n/g, '\r\n'));
    }

    /** One child process, streamed to the terminal as it arrives. */
    function stream(command, args, cwd) {
        return new Promise(resolve => {
            const child = cp.spawn(command, args, { cwd });

            cancel = () => child.kill();

            child.stdout.on('data', chunk => write(String(chunk)));
            child.stderr.on('data', chunk => write(String(chunk)));

            child.on('error', error => {
                write('\n\x1b[31m' + error.message + '\x1b[0m\n');
                cancel = undefined;
                resolve(-1);
            });
            child.on('close', status => { cancel = undefined; resolve(status); });
        });
    }

    /**
     * Everything a run needs, or a message saying what is missing.
     *
     * ⚠️ 'best' IS WHERE THE MACHINE AND THE COMMANDS DIFFER FROM THE TEST
     * PROFILES, deliberately.  'Run File' is a verb and not a claim about a
     * processor, so it takes the machine when there is one and the interpreter
     * when there is not -- and the echoed command line below names which,
     * which is what keeps the fallback honest rather than silent.  A profile
     * called Machine refuses instead.
     */
    function toolsFor(mode, root) {
        const algc = compilerFor(root);
        const algvm = machineFor(root);

        if (mode === 'best') {
            if (algvm) return { mode: 'machine', algc, algvm };
            if (algc) return { mode: 'interpreted', algc, algvm };

            return { failed: NO_COMPILER };
        }

        if (mode === 'machine' && !algvm) return { failed: NO_MACHINE };
        if (mode !== 'machine' && !algc) return { failed: NO_COMPILER };

        return { mode, algc, algvm };
    }

    /**
     * Runs the active file as a program, on one processor or on all three.
     *
     * ⚠️ The working directory is the WORKSPACE ROOT, for every processor and
     * deliberately.  'uses' resolves beside the importing file first and then
     * the working directory [MOD-002], which is why this repository's own
     * instructions say to run from the root -- a file that imports a sibling
     * works either way, one that imports through the root's directory does not.
     */
    async function runProgram(wanted) {
        const editor = vscode.window.activeTextEditor;
        if (!editor || !editor.document.uri.fsPath.endsWith('.a24')) {
            vscode.window.showErrorMessage('Algol-24: no .a24 file is active.');
            return;
        }

        await editor.document.save();

        const file = editor.document.uri.fsPath;
        const root = rootOf(editor.document.uri);
        if (!root) {
            vscode.window.showErrorMessage(
                'Algol-24: this file is not inside an open workspace folder.');
            return;
        }

        const tools = toolsFor(wanted === 'all' ? 'best' : wanted, root);
        if (tools.failed) {
            vscode.window.showErrorMessage('Algol-24: ' + tools.failed);
            return;
        }

        openTerminal().show(true);

        const relative = path.relative(root, file) || path.basename(file);

        // The echoed line names the binary actually being used, which is the
        // only place the choice between a workspace build, an installed one and
        // a configured one is visible -- and, for 'Run File', the only place
        // the choice of PROCESSOR is.
        const shown = where => where.startsWith(root + path.sep)
            ? path.relative(root, where) : where;

        const machine = wanted === 'all' || tools.mode === 'machine';
        const walker = wanted === 'all' || tools.mode === 'interpreted';
        const compiled = wanted === 'all' || tools.mode === 'compiled';

        if (machine && tools.algvm) {
            write('\x1b[36m$ ' + shown(tools.algvm) + ' ' + relative + '\x1b[0m\n');
            write(exitLine(await stream(tools.algvm, [file], root)));
        }

        if (walker && tools.algc) {
            write('\x1b[36m$ ' + shown(tools.algc) + ' ' + relative + '\x1b[0m\n');
            write(exitLine(await stream(tools.algc, [file], root)));
        }

        if (compiled && tools.algc) {
            write('\x1b[36m$ ' + shown(tools.algc) + ' --compile ' + relative
                + '  &&  cc  &&  run\x1b[0m\n');

            const token = { onCancellationRequested: listener => { cancel = listener; } };
            const { out, binary, failure } = await build(tools.algc, root, file, [], token);

            try {
                if (failure) {
                    write(failure.text.endsWith('\n') ? failure.text : failure.text + '\n');
                    write(exitLine(failure.status));
                }
                else {
                    write(exitLine(await stream(binary, [], root)));
                }
            }
            finally {
                fs.rmSync(out, { recursive: true, force: true });
            }
        }

        // ⚠️ SAID RATHER THAN SKIPPED SILENTLY.  'Run File Through Every
        // Processor' with no machine installed would otherwise look like a
        // three-way agreement measured over two.
        if (wanted === 'all' && !tools.algvm)
            write('\x1b[33m[the bytecode machine was not run: none found]\x1b[0m\n');

        write('\n');
    }

    /**
     * Disassembles the active file, which only the machine can do.
     *
     * Worth a command because it is the answer to a question the other two
     * processors cannot be asked: compiled Algol-24 carries no source location
     * at run time by decision [ERR-003], and what a program got compiled INTO
     * is the thing to read when a wrong answer has no obvious cause.
     */
    async function disassemble() {
        const editor = vscode.window.activeTextEditor;
        if (!editor || !editor.document.uri.fsPath.endsWith('.a24')) {
            vscode.window.showErrorMessage('Algol-24: no .a24 file is active.');
            return;
        }

        await editor.document.save();

        const file = editor.document.uri.fsPath;
        const root = rootOf(editor.document.uri);
        if (!root) {
            vscode.window.showErrorMessage(
                'Algol-24: this file is not inside an open workspace folder.');
            return;
        }

        const algvm = machineFor(root);
        if (!algvm) {
            vscode.window.showErrorMessage('Algol-24: ' + NO_MACHINE);
            return;
        }

        openTerminal().show(true);

        const relative = path.relative(root, file) || path.basename(file);
        const shown = algvm.startsWith(root + path.sep)
            ? path.relative(root, algvm) : algvm;

        write('\x1b[36m$ ' + shown + ' --list ' + relative + '\x1b[0m\n');
        write(exitLine(await stream(algvm, ['--list', file], root)));
        write('\n');
    }

    /**
     * ⚠️ The status is worth printing rather than swallowing.  70 is every
     * failure the language reports [ERR-009] -- an uncaught raise and a type
     * error alike -- and 0 means the program reached the end of its statements.
     * Without it a program that raised on its last line looks like one that
     * finished.
     */
    function exitLine(status) {
        if (status === 0) return '\x1b[32m[exit 0]\x1b[0m\n';
        if (status === 70) return '\x1b[31m[exit 70 — the program failed]\x1b[0m\n';

        return '\x1b[31m[exit ' + status + ']\x1b[0m\n';
    }

    context.subscriptions.push(
        vscode.commands.registerCommand('algol24.run', () => runProgram('best')),
        vscode.commands.registerCommand('algol24.runMachine', () => runProgram('machine')),
        vscode.commands.registerCommand('algol24.runInterpreted',
            () => runProgram('interpreted')),
        vscode.commands.registerCommand('algol24.runCompiled', () => runProgram('compiled')),
        vscode.commands.registerCommand('algol24.runAll', () => runProgram('all')),
        vscode.commands.registerCommand('algol24.disassemble', disassemble));

    context.subscriptions.push(vscode.window.onDidCloseTerminal(closing => {
        if (closing === terminal) terminal = undefined;
    }));

    // THE MACHINE IS THE DEFAULT, because it is the processor a suite is
    // cheapest to run on: bytecode against an AST walk is about 6.9x, and a
    // suite is what gets run over and over while a change is being made.  The
    // report is identical, so nothing about the feedback changes with it.
    controller.createRunProfile(
        'Machine', vscode.TestRunProfileKind.Run, handler('machine'), true);

    // The tree walker, which is the DEFINITION where the three disagree -- and
    // the one profile that needs nothing built, since algc is the only binary
    // the language cannot be had without.
    controller.createRunProfile(
        'Interpreted', vscode.TestRunProfileKind.Run, handler('interpreted'), false);

    // The same tests through the C back end.  All three processors must agree,
    // and a disagreement is the class of bug this project exists to catch, so
    // it is worth one click rather than a shell invocation.
    controller.createRunProfile(
        'Compiled', vscode.TestRunProfileKind.Run, handler('compiled'), false);

    discoverAll();
}

function deactivate() {}

module.exports = { activate, deactivate };
