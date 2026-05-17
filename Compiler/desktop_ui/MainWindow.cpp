#include "MainWindow.h"

#include <QPlainTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QProcess>
#include <QFile>
#include <QTemporaryFile>
#include <QMessageBox>
#include <QTextStream>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QStatusBar>
#include <QTabWidget>
#include <QListWidget>
#include <QSplitter>
#include <QFrame>
#include <QDir>
#include <QApplication>
#include <QGuiApplication>
#include <QScreen>
#include <QTimer>
#include <QTimer>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_proc(new QProcess(this))
{
    auto* central = new QWidget(this);
    setCentralWidget(central);
    // ensure white background for a clean 'window' look
    central->setStyleSheet("background-color: white;");
    resize(600, 420);
    setWindowTitle("Compiler UI");
    // ensure window becomes visible and activated on startup
    QTimer::singleShot(350, this, [this]() {
        this->show();
        this->raise();
        this->activateWindow();
        this->setWindowState((this->windowState() & ~Qt::WindowMinimized) | Qt::WindowActive);
    });

    auto* welcome = new QLabel("<h2>欢迎使用编译器</h2>");
    welcome->setTextFormat(Qt::RichText);

    // Prepare editor and output panels (initially hidden from main page)
    // Editor (will be shown when user chooses manual input)
    m_editorFrame = new QFrame();
    m_editorFrame->setFrameShape(QFrame::Box);
    m_editorFrame->setStyleSheet("QFrame { background: #ffffff; border-radius: 6px; border: 1px solid #ddd; padding:8px; }");
    auto* editorLayout = new QVBoxLayout(m_editorFrame);
    editorLayout->addWidget(new QLabel("源代码编辑器"));
    m_inputEdit = new QPlainTextEdit();
    m_inputEdit->setPlaceholderText("在此处手动输入源代码（将保存为临时文件）");
    editorLayout->addWidget(m_inputEdit);

    // Action buttons bar (hidden until manual input selected)
    m_actionBar = new QWidget();
    auto* actionLayout = new QHBoxLayout(m_actionBar);
    actionLayout->setContentsMargins(0,4,0,0);
    m_btnLex = new QPushButton(QStringLiteral("词法分析"));
    m_btnParse = new QPushButton(QStringLiteral("语法分析"));
    m_btnSemantic = new QPushButton(QStringLiteral("语义分析"));
    m_btnOptimize = new QPushButton(QStringLiteral("优化"));
    m_btnCodegen = new QPushButton(QStringLiteral("目标代码生成"));
    m_btnShowSymbolTable = new QPushButton(QStringLiteral("显示符号表"));
    actionLayout->addWidget(m_btnLex);
    actionLayout->addWidget(m_btnParse);
    actionLayout->addWidget(m_btnSemantic);
    actionLayout->addWidget(m_btnOptimize);
    actionLayout->addWidget(m_btnCodegen);
    actionLayout->addWidget(m_btnShowSymbolTable);
    m_actionBar->setVisible(false);
    editorLayout->addWidget(m_actionBar);

    connect(m_btnLex, &QPushButton::clicked, this, &MainWindow::onLex);
    connect(m_btnParse, &QPushButton::clicked, this, &MainWindow::onParse);
    connect(m_btnSemantic, &QPushButton::clicked, this, &MainWindow::onSemantic);
    connect(m_btnOptimize, &QPushButton::clicked, this, &MainWindow::onOptimize);
    connect(m_btnCodegen, &QPushButton::clicked, this, &MainWindow::onCodegen);
    connect(m_btnShowSymbolTable, &QPushButton::clicked, this, &MainWindow::onShowSymTable);

    // Output area moved into editor frame but hidden (user requested removal)
    m_outputEdit = new QPlainTextEdit();
    m_outputEdit->setReadOnly(true);
    m_outputEdit->setVisible(false);
    editorLayout->addWidget(m_outputEdit);

    // create splitter with only editor (no right output panel)
    m_mainSplitter = new QSplitter();
    m_mainSplitter->addWidget(m_editorFrame);
    m_mainSplitter->setVisible(false);

    m_fileLine = nullptr;
    m_chooseBtn = nullptr;
    m_cbTokens = nullptr;
    m_cbQuads = nullptr;
    m_cbCode = nullptr;
    m_tabs = nullptr;
    m_actionRun = nullptr;
    m_actionOpen = nullptr;
    m_actionSave = nullptr;
    m_actionExit = nullptr;
    m_statusLabel = nullptr;
    m_statusRunBtn = nullptr;
    m_fileList = nullptr;

    // Main layout: only welcome label and Start/Exit buttons
    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->addWidget(welcome);
    auto* btnLayout = new QHBoxLayout();
    m_startBtn = new QPushButton(tr("开始"));
    m_exitBtn = new QPushButton(tr("退出"));
    btnLayout->addStretch();
    btnLayout->addWidget(m_startBtn);
    btnLayout->addWidget(m_exitBtn);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);
    mainLayout->addStretch();

    connect(m_startBtn, &QPushButton::clicked, this, &MainWindow::showOptionsDialog);
    connect(m_exitBtn, &QPushButton::clicked, qApp, &QApplication::quit);

    // Connect process signals for logging and lifecycle
    connect(m_proc, &QProcess::readyReadStandardOutput, this, &MainWindow::readStdout);
    connect(m_proc, &QProcess::readyReadStandardError, this, &MainWindow::readStderr);
    connect(m_proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &MainWindow::processFinished);
    connect(m_proc, &QProcess::errorOccurred, this, [this](QProcess::ProcessError err){
        QString msg = QString("Process error: %1").arg((int)err);
        if (m_outputEdit) m_outputEdit->appendPlainText(msg);
        QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
        if (lf.open(QIODevice::Append | QIODevice::Text)) {
            lf.write(msg.toLocal8Bit());
            lf.write("\n");
            lf.close();
        }
    });

    // No toolbar or status bar on the main page (clean UI)

    // support automatic run via command-line: --auto-run <file> [--tokens] [--quads] [--code]
    QStringList args = QCoreApplication::arguments();
    int idx = args.indexOf("--auto-run");
    bool skipWelcome = false;
    if (idx != -1 && idx + 1 < args.size()) {
        QString autoFile = args.at(idx + 1);
        m_fileLine->setText(autoFile);
        if (args.contains("--tokens")) m_cbTokens->setChecked(true);
        if (args.contains("--quads")) m_cbQuads->setChecked(true);
        if (args.contains("--code")) m_cbCode->setChecked(true);
        skipWelcome = true;
        QTimer::singleShot(300, this, [this]() { this->runCompiler(); });
    }

    // All automatic startup dialogs removed; main page shows Start/Exit buttons.
}

void MainWindow::showOptionsDialog()
{
    // Larger framed dialog with three option buttons
    QDialog opts(this);
    opts.setWindowTitle("启动方式");
    // ensure dialog is application-modal and stays on top so it doesn't appear below
    opts.setWindowModality(Qt::ApplicationModal);
    opts.setWindowFlag(Qt::WindowStaysOnTopHint, true);
    auto* lay = new QVBoxLayout(&opts);
    lay->addWidget(new QLabel("请选择输入方式："));
    auto* choices = new QHBoxLayout();
    auto* bManual = new QPushButton("手动输入");
    auto* bFile = new QPushButton("打开文件");
    auto* bExample = new QPushButton("示例演示");
    choices->addWidget(bManual);
    choices->addWidget(bFile);
    choices->addWidget(bExample);
    lay->addLayout(choices);
    opts.setFixedSize(600, 240);
    if (QScreen* screen = QGuiApplication::primaryScreen()) {
        opts.move(screen->geometry().center() - opts.rect().center());
    } else {
        opts.move(this->geometry().center() - opts.rect().center());
    }

    // bring dialog to front and activate it
    opts.raise();
    opts.activateWindow();
    
#ifdef Q_OS_WIN
    // Force the dialog to be top-most briefly to avoid being behind other windows
    HWND h = (HWND)opts.winId();
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    SetForegroundWindow(h);
    SetActiveWindow(h);
#endif

    connect(bManual, &QPushButton::clicked, &opts, [this, &opts]() {
        if (m_mainSplitter) {
                m_mainSplitter->setVisible(true);
                m_mainSplitter->setSizes(QList<int>() << 700);
        }
        if (m_inputEdit) m_inputEdit->setFocus();
        if (m_actionBar) m_actionBar->setVisible(true);
        opts.accept();
    });
    connect(bFile, &QPushButton::clicked, &opts, [this, &opts]() {
        chooseFile();
        opts.accept();
    });
    connect(bExample, &QPushButton::clicked, &opts, [this, &opts]() {
        if (m_inputEdit) m_inputEdit->setPlainText("int main() { return 0; }");
        if (m_inputEdit) m_inputEdit->setFocus();
        opts.accept();
    });

    opts.exec();
    
#ifdef Q_OS_WIN
    // clear top-most flag after dialog closed
    if (h) SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
#endif
}

// All dialog-based startup UI removed; keep only embedded welcome label.

MainWindow::~MainWindow() {}

void MainWindow::chooseFile()
{
    QString f = QFileDialog::getOpenFileName(this, "Select source file", QString(), "Text Files (*.txt *.src *.c *.cpp);;All Files (*)");
    if (!f.isEmpty()) {
        if (!m_fileLine) m_fileLine = new QLineEdit();
        m_fileLine->setText(f);
        // show editor/output when a file is selected
        if (m_mainSplitter && !m_mainSplitter->isVisible()) m_mainSplitter->setVisible(true);
        // load file into editor
        QFile file(f);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            if (m_inputEdit) m_inputEdit->setPlainText(in.readAll());
            file.close();
        }
    }
}

void MainWindow::runCompiler()
{
    m_outputEdit->clear();

    QString sourcePath = (m_fileLine ? m_fileLine->text() : QString());
    bool useTemp = false;
    if (sourcePath.isEmpty()) {
        // save inputEdit to temp file
        QTemporaryFile tmp(QDir::tempPath() + QDir::separator() + "compiler_input_XXXXXX.txt");
        tmp.setAutoRemove(false);
        if (!tmp.open()) {
            QMessageBox::critical(this, "Error", "Failed to create temporary file");
            return;
        }
        QTextStream out(&tmp);
        out << m_inputEdit->toPlainText();
        tmp.close();
        sourcePath = tmp.fileName();
        m_tempFile = sourcePath;
        useTemp = true;
    }

    QString program = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QDir::separator() + "../build/bin/Release/compiler.exe");
    // fallback: try executable next to UI, then attempt to resolve up to repo root and look in build/bin/Release
    if (!QFile::exists(program)) {
        QString alt = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QDir::separator() + "compiler.exe");
        if (QFile::exists(alt)) program = alt;
        else {
            QDir d(QCoreApplication::applicationDirPath());
            // walk up three levels to reach repository root if we're in desktop_ui/build/Release
            for (int i = 0; i < 3; ++i) d.cdUp();
            QString repoCandidate = QDir::toNativeSeparators(d.filePath("build/bin/Release/compiler.exe"));
            if (QFile::exists(repoCandidate)) program = repoCandidate;
        }
    }

    if (!QFile::exists(program)) {
        QMessageBox::critical(this, "Error", QString("compiler.exe not found at %1").arg(program));
        return;
    }

    // diagnostic: write starter info to temp log so automated checks can see progress
    QFile dbg(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
    if (dbg.open(QIODevice::Append | QIODevice::Text)) {
        dbg.write("START_RUN\n");
        dbg.write(QString("Program: %1\n").arg(program).toLocal8Bit());
        dbg.close();
    }

    QStringList args;
    if (m_cbTokens && m_cbTokens->isChecked()) args << "--tokens";
    if (m_cbQuads && m_cbQuads->isChecked()) args << "--quads";
    if (m_cbCode && m_cbCode->isChecked()) args << "--code";
    args << sourcePath;

    // On Windows, prevent child console popup by setting CREATE_NO_WINDOW
#ifdef Q_OS_WIN
    m_proc->setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *args){
        args->flags |= CREATE_NO_WINDOW;
    });
#endif
    m_proc->start(program, args);
    if (!m_proc->waitForStarted(3000)) {
        QMessageBox::critical(this, "Error", "Failed to start compiler process");
        return;
    }

    if (m_statusLabel) m_statusLabel->setText("Running...");
    if (m_statusRunBtn) m_statusRunBtn->setEnabled(false);
    if (m_startBtn) m_startBtn->setEnabled(false);
    if (m_exitBtn) m_exitBtn->setEnabled(false);
    if (m_actionRun) m_actionRun->setEnabled(false);

    m_outputEdit->appendPlainText("Process started: " + program + " " + args.join(' '));
}

void MainWindow::runCompilerWithArgs(const QStringList& extraArgs)
{
    // log entry for diagnostics
    QFile lfdbg(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
    if (lfdbg.open(QIODevice::Append | QIODevice::Text)) {
        lfdbg.write("[runCompilerWithArgs] entered\n");
        lfdbg.close();
    }

    try {
    m_outputEdit->clear();

    QString sourcePath = (m_fileLine ? m_fileLine->text() : QString());
    bool useTemp = false;
    if (sourcePath.isEmpty()) {
        QTemporaryFile tmp(QDir::tempPath() + QDir::separator() + "compiler_input_XXXXXX.txt");
        tmp.setAutoRemove(false);
        if (!tmp.open()) {
            QMessageBox::critical(this, "Error", "Failed to create temporary file");
            return;
        }
        QTextStream out(&tmp);
        out << m_inputEdit->toPlainText();
        tmp.close();
        sourcePath = tmp.fileName();
        m_tempFile = sourcePath;
        useTemp = true;
    }

    QString program = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QDir::separator() + "../build/bin/Release/compiler.exe");
    if (!QFile::exists(program)) {
        QString alt = QDir::toNativeSeparators(QCoreApplication::applicationDirPath() + QDir::separator() + "compiler.exe");
        if (QFile::exists(alt)) program = alt;
        else {
            QDir d(QCoreApplication::applicationDirPath());
            for (int i = 0; i < 3; ++i) d.cdUp();
            QString repoCandidate = QDir::toNativeSeparators(d.filePath("build/bin/Release/compiler.exe"));
            if (QFile::exists(repoCandidate)) program = repoCandidate;
        }
    }

    if (!QFile::exists(program)) {
        QMessageBox::critical(this, "Error", QString("compiler.exe not found at %1").arg(program));
        return;
    }

    QStringList args = extraArgs;
    args << sourcePath;
    // defensive: ensure optional checkboxes not dereferenced elsewhere
    Q_UNUSED(m_cbTokens); Q_UNUSED(m_cbQuads); Q_UNUSED(m_cbCode);

#ifdef Q_OS_WIN
    m_proc->setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *args){
        args->flags |= CREATE_NO_WINDOW;
    });
#endif
    m_proc->start(program, args);
    if (!m_proc->waitForStarted(3000)) {
        QMessageBox::critical(this, "Error", "Failed to start compiler process");
        return;
    }
    if (m_statusLabel) m_statusLabel->setText("Running...");
    if (m_statusRunBtn) m_statusRunBtn->setEnabled(false);
    if (m_startBtn) m_startBtn->setEnabled(false);
    if (m_exitBtn) m_exitBtn->setEnabled(false);
    if (m_actionRun) m_actionRun->setEnabled(false);
    m_outputEdit->appendPlainText("Process started: " + program + " " + args.join(' '));
    // log exit
    if (lfdbg.open(QIODevice::Append | QIODevice::Text)) {
        lfdbg.write("[runCompilerWithArgs] started process\n");
        lfdbg.close();
    }
    } catch (const std::exception& e) {
        if (m_outputEdit) m_outputEdit->appendPlainText(QString("Exception: %1").arg(e.what()));
        if (lfdbg.open(QIODevice::Append | QIODevice::Text)) {
            lfdbg.write(QString("[runCompilerWithArgs] exception: %1\n").arg(e.what()).toLocal8Bit());
            lfdbg.close();
        }
    }
}

void MainWindow::onLex() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onLex] clicked\n"); lf.close(); }
    m_lastRequestedAction = "tokens";
    try { runCompilerWithArgs(QStringList() << "--tokens"); } catch (...) {}
}
void MainWindow::onParse() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onParse] clicked\n"); lf.close(); }
    m_lastRequestedAction = "parse";
    try { runCompilerWithArgs(QStringList() << "--first" << "--follow" << "--select" << "--ll1" << "--slr"); } catch (...) {}
}
void MainWindow::onSemantic() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onSemantic] clicked\n"); lf.close(); }
    m_lastRequestedAction = "semantic";
    try { runCompilerWithArgs(QStringList() << "--tokens" << "--quads"); } catch (...) {}
}
void MainWindow::onOptimize() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onOptimize] clicked\n"); lf.close(); }
    m_lastRequestedAction = "optimize";
    try { runCompilerWithArgs(QStringList() << "--optimized"); } catch (...) {}
}
void MainWindow::onCodegen() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onCodegen] clicked\n"); lf.close(); }
    m_lastRequestedAction = "codegen";
    try { runCompilerWithArgs(QStringList() << "--code"); } catch (...) {}
}
void MainWindow::onShowSymTable() {
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt"); if (lf.open(QIODevice::Append | QIODevice::Text)) { lf.write("[onShowSymTable] clicked\n"); lf.close(); }
    m_lastRequestedAction = "symtable";
    try { runCompilerWithArgs(QStringList() << "--symtable"); } catch (...) {}
}

void MainWindow::readStdout()
{
    QByteArray b = m_proc->readAllStandardOutput();
    QString text = QString::fromLocal8Bit(b);
    m_outputEdit->appendPlainText(text);
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
    if (lf.open(QIODevice::Append | QIODevice::Text)) {
        lf.write(text.toLocal8Bit());
        lf.write("\n");
        lf.close();
    }
}

void MainWindow::readStderr()
{
    QByteArray b = m_proc->readAllStandardError();
    QString text = QString::fromLocal8Bit(b);
    m_outputEdit->appendPlainText(text);
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
    if (lf.open(QIODevice::Append | QIODevice::Text)) {
        lf.write(text.toLocal8Bit());
        lf.write("\n");
        lf.close();
    }
}

void MainWindow::processFinished(int exitCode, QProcess::ExitStatus status)
{
    Q_UNUSED(status)
    QString done = QString("Process finished with code %1").arg(exitCode);
    m_outputEdit->appendPlainText(done);
    QFile lf(QDir::tempPath() + QDir::separator() + "compiler_ui_output.txt");
    if (lf.open(QIODevice::Append | QIODevice::Text)) {
        lf.write(done.toLocal8Bit());
        lf.write("\n");
        lf.close();
    }
    if (!m_tempFile.isEmpty()) {
        m_outputEdit->appendPlainText(QString("Temporary input saved: %1").arg(m_tempFile));
        m_tempFile.clear();
    }
    if (m_startBtn) m_startBtn->setEnabled(true);
    if (m_exitBtn) m_exitBtn->setEnabled(true);

    // If a UI action requested output, show it in a modal dialog for visibility
    if (!m_lastRequestedAction.isEmpty()) {
        if (m_lastRequestedAction == "tokens") {
            // parse token stream from full output and display cleaned list
            QString full = m_outputEdit->toPlainText();
            QStringList lines = full.split('\n');
            int start = -1;
            for (int i = 0; i < lines.size(); ++i) {
                if (lines[i].contains("Token Stream:", Qt::CaseInsensitive)) { start = i + 1; break; }
            }
            QDialog dlg(this);
            dlg.setWindowTitle("Token 列表");
            dlg.resize(480, 320);
            QVBoxLayout* l = new QVBoxLayout(&dlg);
            QPlainTextEdit* view = new QPlainTextEdit();
            view->setReadOnly(true);
            if (start == -1) {
                // fallback: show whole output
                view->setPlainText(full);
            } else {
                QStringList toks;
                for (int i = start; i < lines.size(); ++i) {
                    QString s = lines[i].trimmed();
                    if (s.isEmpty()) break;
                    if (s.startsWith("---")) break;
                    // expected format: [0] token
                    int rb = s.indexOf(']');
                    QString tokenText;
                    if (rb != -1) tokenText = s.mid(rb + 1).trimmed();
                    else tokenText = s;
                    if (!tokenText.isEmpty()) toks << tokenText;
                }
                QString out;
                for (int k = 0; k < toks.size(); ++k) out += QString("%1. %2\n").arg(k + 1).arg(toks[k]);
                out += QString("\nTotal: %1 token(s)").arg(toks.size());
                view->setPlainText(out);
            }
            l->addWidget(view);
            dlg.exec();
        } else {
            QDialog dlg(this);
            dlg.setWindowTitle(QString("结果：%1").arg(m_lastRequestedAction));
            dlg.resize(640, 480);
            QVBoxLayout* l = new QVBoxLayout(&dlg);
            QPlainTextEdit* view = new QPlainTextEdit();
            view->setReadOnly(true);
            view->setPlainText(m_outputEdit->toPlainText());
            l->addWidget(view);
            dlg.exec();
        }
        m_lastRequestedAction.clear();
    }
}

void MainWindow::openFile()
{
    chooseFile();
}

void MainWindow::saveFile()
{
    QString path = (m_fileLine ? m_fileLine->text() : QString());
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(this, "Save source as", QString(), "Text Files (*.txt);;All Files (*)");
        if (path.isEmpty()) return;
        if (!m_fileLine) m_fileLine = new QLineEdit();
        m_fileLine->setText(path);
    }

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Failed to save file");
        return;
    }
    QTextStream out(&f);
    // if manual tab is selected, save its contents, else do nothing
    if (m_tabs && m_tabs->currentIndex() == 1) {
        out << m_inputEdit->toPlainText();
    }
    f.close();
    if (m_statusLabel) m_statusLabel->setText("Saved");
}

void MainWindow::runFromToolbar()
{
    runCompiler();
}
