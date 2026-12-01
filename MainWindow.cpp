#include "MainWindow.h"

#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QStandardPaths>
#include <QTextEdit>
#include <QUrl>
#include <QVBoxLayout>
#include <QDir>
#include <QCoreApplication>
#include <QDateTime>
#include <QRegularExpression>
#include <QNetworkRequest>
#include <QProcessEnvironment>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("MYRAA AUDIO DOWNLOADER");
    setMinimumSize(780, 620);
    saveDirectory_ = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    if (saveDirectory_.isEmpty())
        saveDirectory_ = QDir::homePath();

    setStyleSheet(R"(
        QMainWindow, QWidget { background:#070b14; color:#e8f7ff; }
        QLabel#brand { color:#22d3ee; font-size:27px; font-weight:800; letter-spacing:2px; }
        QLabel#subtitle { color:#8ba9bd; font-size:10px; letter-spacing:3px; }
        QLineEdit, QComboBox, QTextEdit {
            background:#101a2a; border:1px solid #1c5266; border-radius:9px;
            padding:11px; color:#e8f7ff; selection-background-color:#087f99;
        }
        QComboBox QAbstractItemView { background:#101a2a; color:white; }
        QPushButton {
            background:#0c3445; border:1px solid #22d3ee; border-radius:9px;
            padding:11px 16px; color:#dffaff; font-weight:700;
        }
        QPushButton:hover { background:#12536a; }
        QPushButton:disabled { color:#617481; border-color:#334653; background:#17202a; }
        QPushButton#download { background:#00a6c7; color:#001018; font-size:14px; padding:15px; }
        QProgressBar { border:1px solid #1c5266; border-radius:7px; background:#101a2a;
                       height:18px; text-align:center; }
        QProgressBar::chunk { background:#16c7e8; border-radius:6px; }
        QFrame#panel { background:#0b1321; border:1px solid #18394b; border-radius:16px; }
    )");

    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(30, 24, 30, 24);
    root->setSpacing(15);

    auto *brand = new QLabel("MYRAA AUDIO");
    brand->setObjectName("brand");
    brand->setAlignment(Qt::AlignCenter);
    auto *subtitle = new QLabel("NATIVE C++17  •  WINDOWS DESKTOP");
    subtitle->setObjectName("subtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    root->addWidget(brand);
    root->addWidget(subtitle);

    auto *panel = new QFrame;
    panel->setObjectName("panel");
    auto *form = new QVBoxLayout(panel);
    form->setContentsMargins(22, 22, 22, 22);
    form->setSpacing(12);

    form->addWidget(new QLabel("DIRECT MEDIA FILE URL"));
    urlEdit_ = new QLineEdit;
    urlEdit_->setPlaceholderText("Paste a direct .mp3/.wav/.m4a or authorized media-file URL");
    form->addWidget(urlEdit_);

    auto *options = new QHBoxLayout;
    auto *formatColumn = new QVBoxLayout;
    formatColumn->addWidget(new QLabel("OUTPUT FORMAT"));
    formatCombo_ = new QComboBox;
    formatCombo_->addItems({"MP3", "WAV", "M4A"});
    formatColumn->addWidget(formatCombo_);
    auto *qualityColumn = new QVBoxLayout;
    qualityColumn->addWidget(new QLabel("AUDIO BITRATE"));
    qualityCombo_ = new QComboBox;
    qualityCombo_->addItems({"320 kbps", "192 kbps", "128 kbps"});
    qualityColumn->addWidget(qualityCombo_);
    options->addLayout(formatColumn);
    options->addLayout(qualityColumn);
    form->addLayout(options);

    form->addWidget(new QLabel("SAVE LOCATION"));
    auto *folderRow = new QHBoxLayout;
    folderEdit_ = new QLineEdit(saveDirectory_);
    folderEdit_->setReadOnly(true);
    auto *browseButton = new QPushButton("BROWSE");
    connect(browseButton, &QPushButton::clicked, this, &MainWindow::chooseFolder);
    folderRow->addWidget(folderEdit_, 1);
    folderRow->addWidget(browseButton);
    form->addLayout(folderRow);

    downloadButton_ = new QPushButton("↓   DOWNLOAD & CONVERT");
    downloadButton_->setObjectName("download");
    connect(downloadButton_, &QPushButton::clicked, this, &MainWindow::startDownload);
    form->addWidget(downloadButton_);

    progressBar_ = new QProgressBar;
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    form->addWidget(progressBar_);

    statusLabel_ = new QLabel("READY  •  Waiting for a direct media URL");
    statusLabel_->setStyleSheet("color:#7fbbce;");
    form->addWidget(statusLabel_);
    root->addWidget(panel);

    logBox_ = new QTextEdit;
    logBox_->setReadOnly(true);
    logBox_->setMaximumHeight(105);
    logBox_->setPlaceholderText("Activity log");
    root->addWidget(logBox_);

    auto *notice = new QLabel(
        "Only use direct media links that you own or are authorized to download. "
        "This app does not extract streams from YouTube or bypass platform restrictions.");
    notice->setWordWrap(true);
    notice->setStyleSheet("color:#78909f; font-size:10px;");
    root->addWidget(notice);

    setCentralWidget(central);
}

MainWindow::~MainWindow()
{
    if (reply_) {
        reply_->abort();
        reply_->deleteLater();
    }
    if (inputFile_) {
        inputFile_->close();
        delete inputFile_;
    }
}

void MainWindow::chooseFolder()
{
    const QString selected = QFileDialog::getExistingDirectory(this, "Choose output folder", saveDirectory_);
    if (!selected.isEmpty()) {
        saveDirectory_ = selected;
        folderEdit_->setText(selected);
    }
}

void MainWindow::setBusy(bool busy)
{
    downloadButton_->setEnabled(!busy);
    urlEdit_->setEnabled(!busy);
    formatCombo_->setEnabled(!busy);
    qualityCombo_->setEnabled(!busy);
}

void MainWindow::appendLog(const QString &message)
{
    logBox_->append(QDateTime::currentDateTime().toString("hh:mm:ss") + "  " + message.toHtmlEscaped());
}

QString MainWindow::ffmpegPath() const
{
    const QString appDir = QCoreApplication::applicationDirPath();
#ifdef Q_OS_WIN
    const QString bundled = appDir + "/ffmpeg.exe";
    if (QFileInfo::exists(bundled))
        return bundled;
    return "ffmpeg.exe"; // fallback to PATH during development
#else
    return "ffmpeg";
#endif
}

QString MainWindow::safeOutputBaseName() const
{
    QString name = "MYRAA_Audio";
    const QUrl url(urlEdit_->text().trimmed());
    const QString pathName = QFileInfo(url.path()).completeBaseName();
    if (!pathName.isEmpty())
        name = pathName;
    name.replace(QRegularExpression(R"([<>:"/\\|?*])"), "_");
    return name.left(100);
}

void MainWindow::startDownload()
{
    const QUrl url(urlEdit_->text().trimmed());
    if (!url.isValid() || (url.scheme() != "https" && url.scheme() != "http") || url.host().isEmpty()) {
        QMessageBox::warning(this, "Invalid URL", "Enter a valid direct HTTP/HTTPS media-file URL.");
        return;
    }
    if (!QDir(saveDirectory_).exists()) {
        QMessageBox::warning(this, "Folder missing", "Choose an existing output folder.");
        return;
    }
    if (QFileInfo::exists(ffmpegPath()) == false && ffmpegPath() == "ffmpeg.exe") {
        // PATH fallback is allowed; QProcess will report a clear error if it is absent.
    }

    const QString suffix = url.path().section('.', -1).toLower();
    if (suffix != "mp3" && suffix != "wav" && suffix != "m4a" &&
        suffix != "aac" && suffix != "flac" && suffix != "ogg" && suffix != "opus") {
        QMessageBox::warning(this, "Unsupported link",
            "This starter accepts direct audio-file links (MP3, WAV, M4A, AAC, FLAC, OGG or OPUS), "
            "not watch-page links or streaming playlist URLs.");
        return;
    }

    const QString base = safeOutputBaseName();
    inputPath_ = saveDirectory_ + "/" + base + "_source." + suffix;
    outputPath_ = saveDirectory_ + "/" + base + "." + formatCombo_->currentText().toLower();

    if (QFileInfo::exists(outputPath_)) {
        const auto answer = QMessageBox::question(this, "Replace file?",
            "The output file already exists. Replace it?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (answer != QMessageBox::Yes)
            return;
    }

    if (inputFile_) {
        delete inputFile_;
        inputFile_ = nullptr;
    }
    inputFile_ = new QFile(inputPath_);
    if (!inputFile_->open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "File error", "Cannot create temporary file:\n" + inputPath_);
        delete inputFile_;
        inputFile_ = nullptr;
        return;
    }

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "MYRAA-Audio-Downloader/1.0");
    request.setTransferTimeout(60000);

    reply_ = network_.get(request);
    connect(reply_, &QNetworkReply::readyRead, this, &MainWindow::onReadyRead);
    connect(reply_, &QNetworkReply::downloadProgress, this, &MainWindow::onDownloadProgress);
    connect(reply_, &QNetworkReply::finished, this, &MainWindow::onDownloadFinished);

    progressBar_->setValue(0);
    statusLabel_->setText("CONNECTING…");
    appendLog("Request started.");
    setBusy(true);
}

void MainWindow::onReadyRead()
{
    if (reply_ && inputFile_)
        inputFile_->write(reply_->readAll());
}

void MainWindow::onDownloadProgress(qint64 received, qint64 total)
{
    if (total > 0) {
        const int percent = static_cast<int>((received * 100) / total);
        progressBar_->setValue(percent);
        statusLabel_->setText(QString("DOWNLOADING  •  %1%").arg(percent));
    } else {
        statusLabel_->setText(QString("DOWNLOADING  •  %1 bytes").arg(received));
    }
}

void MainWindow::onDownloadFinished()
{
    if (reply_ && inputFile_)
        inputFile_->write(reply_->readAll());

    const bool networkError = !reply_ || reply_->error() != QNetworkReply::NoError;
    const QString errorText = reply_ ? reply_->errorString() : "Network request failed.";
    if (reply_) {
        reply_->deleteLater();
        reply_ = nullptr;
    }
    if (inputFile_) {
        inputFile_->flush();
        inputFile_->close();
    }

    if (networkError) {
        if (inputFile_)
            QFile::remove(inputPath_);
        setBusy(false);
        statusLabel_->setText("DOWNLOAD FAILED");
        appendLog("Network error: " + errorText);
        QMessageBox::critical(this, "Download failed", errorText);
        return;
    }

    statusLabel_->setText("CONVERTING WITH FFMPEG…");
    appendLog("Download complete. Starting FFmpeg conversion.");

    if (!ffmpeg_)
        ffmpeg_ = new QProcess(this);

    disconnect(ffmpeg_, nullptr, this, nullptr);
    connect(ffmpeg_, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this, &MainWindow::onFfmpegFinished);
    connect(ffmpeg_, &QProcess::errorOccurred, this, &MainWindow::onFfmpegError);

    QStringList args;
    args << "-y" << "-i" << inputPath_;
    const QString format = formatCombo_->currentText().toLower();
    if (format == "mp3") {
        args << "-vn" << "-codec:a" << "libmp3lame"
             << "-b:a" << qualityCombo_->currentText().split(' ').first() + "k";
    } else if (format == "m4a") {
        args << "-vn" << "-codec:a" << "aac"
             << "-b:a" << qualityCombo_->currentText().split(' ').first() + "k";
    } else {
        args << "-vn" << "-codec:a" << "pcm_s16le";
    }
    args << outputPath_;

    ffmpeg_->start(ffmpegPath(), args);
    if (!ffmpeg_->waitForStarted(3000)) {
        setBusy(false);
        statusLabel_->setText("FFMPEG NOT FOUND");
        appendLog("Could not start FFmpeg. Place ffmpeg.exe beside the app.");
        QMessageBox::critical(this, "FFmpeg missing",
            "Place ffmpeg.exe beside MYRAA_Audio_Downloader.exe, or add FFmpeg to PATH.");
        return;
    }
}

void MainWindow::onFfmpegFinished(int exitCode, QProcess::ExitStatus status)
{
    setBusy(false);
    if (status == QProcess::NormalExit && exitCode == 0 && QFileInfo::exists(outputPath_)) {
        progressBar_->setValue(100);
        statusLabel_->setText("COMPLETE  •  AUDIO SAVED");
        appendLog("Saved: " + outputPath_);
        QMessageBox::information(this, "Complete", "Audio saved:\n" + outputPath_);
    } else {
        statusLabel_->setText("CONVERSION FAILED");
        const QString details = ffmpeg_ ? QString::fromLocal8Bit(ffmpeg_->readAllStandardError()) : QString();
        appendLog("FFmpeg conversion failed. " + details);
        QMessageBox::critical(this, "Conversion failed",
            "FFmpeg could not convert this file.\n\n" + details);
    }
    if (inputFile_) {
        delete inputFile_;
        inputFile_ = nullptr;
    }
    QFile::remove(inputPath_);
}

void MainWindow::onFfmpegError(QProcess::ProcessError error)
{
    Q_UNUSED(error);
    if (ffmpeg_ && ffmpeg_->state() == QProcess::NotRunning) {
        setBusy(false);
        statusLabel_->setText("FFMPEG ERROR");
        appendLog("FFmpeg process error: " + ffmpeg_->errorString());
    }
}
