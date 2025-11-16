#include "mainwindow.h"
#include <QApplication>
#include <QStyle>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_player(nullptr)
    , m_videoWidget(nullptr)
    , m_audioOutput(nullptr)
    , m_isSeekable(false)
{
    // 初始化多媒体组件
    m_player = new QMediaPlayer(this);
    m_videoWidget = new QVideoWidget(this);
    m_audioOutput = new QAudioOutput(this);

    // 设置视频输出和音频输出
    m_player->setVideoOutput(m_videoWidget);
    m_player->setAudioOutput(m_audioOutput);

    // 设置初始音量
    m_audioOutput->setVolume(0.5);

    createUI();
    setupConnections();

    setWindowTitle("Qt视频播放器");
    resize(800, 600);
}

MainWindow::~MainWindow()
{
    if (m_player) {
        m_player->stop();
    }
}

void MainWindow::createUI()
{
    // 设置中央部件为视频显示部件
    setCentralWidget(m_videoWidget);

    // 创建控制按钮
    m_openButton = new QPushButton("打开文件", this);
    m_playButton = new QPushButton("播放", this);
    m_pauseButton = new QPushButton("暂停", this);
    m_stopButton = new QPushButton("停止", this);
    m_forwardButton = new QPushButton("前进", this);
    m_backwardButton = new QPushButton("后退", this);

    // 设置图标
    m_openButton->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    m_playButton->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    m_pauseButton->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    m_stopButton->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    m_forwardButton->setIcon(style()->standardIcon(QStyle::SP_MediaSeekForward));
    m_backwardButton->setIcon(style()->standardIcon(QStyle::SP_MediaSeekBackward));

    // 创建进度条和音量条
    m_positionSlider = new QSlider(Qt::Horizontal, this);
    m_positionSlider->setRange(0, 0);
    m_positionSlider->setEnabled(false);

    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(50);

    // 创建时间标签
    m_positionLabel = new QLabel("00:00", this);
    m_durationLabel = new QLabel("00:00", this);
    m_statusLabel = new QLabel("就绪", this);

    // 创建工具栏
    QToolBar *toolBar = new QToolBar(this);
    toolBar->addWidget(m_openButton);
    toolBar->addSeparator();
    toolBar->addWidget(m_backwardButton);
    toolBar->addWidget(m_playButton);
    toolBar->addWidget(m_pauseButton);
    toolBar->addWidget(m_stopButton);
    toolBar->addWidget(m_forwardButton);
    toolBar->addSeparator();
    toolBar->addWidget(new QLabel("进度:", this));
    toolBar->addWidget(m_positionSlider);
    toolBar->addWidget(m_positionLabel);
    toolBar->addWidget(new QLabel("/", this));
    toolBar->addWidget(m_durationLabel);
    toolBar->addSeparator();
    toolBar->addWidget(new QLabel("音量:", this));
    toolBar->addWidget(m_volumeSlider);

    addToolBar(toolBar);

    // 创建状态栏
    statusBar()->addPermanentWidget(m_statusLabel);
}

void MainWindow::setupConnections()
{
    // 连接按钮信号
    connect(m_openButton, &QPushButton::clicked, this, &MainWindow::openFile);
    connect(m_playButton, &QPushButton::clicked, this, &MainWindow::playVideo);
    connect(m_pauseButton, &QPushButton::clicked, this, &MainWindow::pauseVideo);
    connect(m_stopButton, &QPushButton::clicked, this, &MainWindow::stopVideo);
    connect(m_forwardButton, &QPushButton::clicked, this, &MainWindow::seekForward);
    connect(m_backwardButton, &QPushButton::clicked, this, &MainWindow::seekBackward);

    // 连接滑块信号
    connect(m_positionSlider, &QSlider::sliderMoved, this, &MainWindow::setPosition);
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::setVolume);

    // 连接播放器信号
    connect(m_player, &QMediaPlayer::positionChanged, this, &MainWindow::updatePosition);
    connect(m_player, &QMediaPlayer::durationChanged, this, &MainWindow::updateDuration);
    connect(m_player, &QMediaPlayer::playbackStateChanged, this, &MainWindow::handlePlayerStateChanged);
    connect(m_player, &QMediaPlayer::errorOccurred, this, &MainWindow::handlePlayerError);
    connect(m_player, &QMediaPlayer::seekableChanged, this, [this](bool seekable) {
        m_isSeekable = seekable;
        m_positionSlider->setEnabled(seekable);
    });
}

void MainWindow::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "打开视频文件",
                                                    "",
                                                    "视频文件 (*.mp4 *.avi *.mkv *.mov *.wmv *.flv *.mpg *.mpeg *.webm *.3gp);;所有文件 (*.*)");

    if (!fileName.isEmpty()) {
        // 停止当前播放
        m_player->stop();

        // 设置新的媒体文件
        m_player->setSource(QUrl::fromLocalFile(fileName));

        // 更新状态
        m_statusLabel->setText("已加载: " + QFileInfo(fileName).fileName());
        statusBar()->showMessage("文件已加载: " + fileName);

        // 自动开始播放
        playVideo();
    }
}

void MainWindow::playVideo()
{
    if (m_player->mediaStatus() == QMediaPlayer::NoMedia) {
        QMessageBox::information(this, "提示", "请先打开一个视频文件");
        return;
    }

    m_player->play();
    statusBar()->showMessage("播放中");
}

void MainWindow::pauseVideo()
{
    m_player->pause();
    statusBar()->showMessage("已暂停");
}

void MainWindow::stopVideo()
{
    m_player->stop();
    statusBar()->showMessage("已停止");
}

void MainWindow::seekForward()
{
    if (m_isSeekable) {
        qint64 newPosition = m_player->position() + 10000; // 前进10秒
        if (newPosition > m_player->duration()) {
            newPosition = m_player->duration();
        }
        m_player->setPosition(newPosition);
    }
}

void MainWindow::seekBackward()
{
    if (m_isSeekable) {
        qint64 newPosition = m_player->position() - 10000; // 后退10秒
        if (newPosition < 0) {
            newPosition = 0;
        }
        m_player->setPosition(newPosition);
    }
}

void MainWindow::setPosition(int position)
{
    if (m_isSeekable) {
        m_player->setPosition(position);
    }
}

void MainWindow::setVolume(int volume)
{
    m_audioOutput->setVolume(volume / 100.0);
    m_statusLabel->setText(QString("音量: %1%").arg(volume));
}

void MainWindow::updatePosition(qint64 position)
{
    if (!m_positionSlider->isSliderDown() || !m_isSeekable) {
        m_positionSlider->setValue(position);
    }

    QTime currentTime(0, 0, 0);
    currentTime = currentTime.addMSecs(position);
    m_positionLabel->setText(currentTime.toString("mm:ss"));
}

void MainWindow::updateDuration(qint64 duration)
{
    m_positionSlider->setRange(0, duration);

    QTime totalTime(0, 0, 0);
    totalTime = totalTime.addMSecs(duration);
    m_durationLabel->setText(totalTime.toString("mm:ss"));
}

void MainWindow::handlePlayerStateChanged(QMediaPlayer::PlaybackState state)
{
    switch (state) {
    case QMediaPlayer::PlayingState:
        m_playButton->setEnabled(false);
        m_pauseButton->setEnabled(true);
        m_stopButton->setEnabled(true);
        break;
    case QMediaPlayer::PausedState:
        m_playButton->setEnabled(true);
        m_pauseButton->setEnabled(false);
        m_stopButton->setEnabled(true);
        break;
    case QMediaPlayer::StoppedState:
        m_playButton->setEnabled(true);
        m_pauseButton->setEnabled(false);
        m_stopButton->setEnabled(false);
        break;
    }
}

void MainWindow::handlePlayerError(QMediaPlayer::Error error, const QString &errorString)
{
    if (error != QMediaPlayer::NoError) {
        QMessageBox::warning(this, "播放错误",
                             QString("错误代码: %1\n错误信息: %2").arg(error).arg(errorString));
        m_statusLabel->setText("播放错误: " + errorString);
    }
}
