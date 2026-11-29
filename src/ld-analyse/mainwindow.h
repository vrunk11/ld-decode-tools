/******************************************************************************
 * mainwindow.h
 * ld-analyse - TBC output analysis GUI
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 * SPDX-FileCopyrightText: 2018-2025 Simon Inns
 *
 * This file is part of ld-decode-tools.
 ******************************************************************************/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtDebug>
#include <QStandardPaths>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QLabel>
#include <QMouseEvent>
#include <QTimer>
#include <QStyle>
#include <QMenu>
#include <QMenuBar>
#include <QActionGroup>
#include <QPushButton>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QPainter>
#include <QMap>
#include <QHash>
#include <QElapsedTimer>
#include <QTemporaryFile>
#include <memory>
#include <QIcon>

#include <QPointer>
#include <QDockWidget>
#include <QActionGroup>
#include <QMenu>
#include "oscilloscopedialog.h"
#include "vectorscopedialog.h"
#include "aboutdialog.h"
#include "vbidialog.h"
#include "dropoutanalysisdialog.h"
#include "snranalysisdialog.h"
#include "busydialog.h"
#include "closedcaptionsdialog.h"
#include "videoparametersdialog.h"
#include "chromadecoderconfigdialog.h"
#include "configuration.h"
#include "shortcutsdialog.h"
#include "remotelogic.h"
#include "remotewidget.h"
#include "infopanel.h"
#include "seekbar.h"
#include "pintitlebar.h"
#include "chaptermarks.h"
#include "chapterlistdialog.h"
#include <QToolButton>
#include "tbcsource.h"
#include "playbackcontroller.h"
#include "playbackrenderer.h"
#include "externalrenderer.h"
#include "vlcrenderer.h"
#include "renderersettings.h"
#include "scopeupdater.h"
#include "stackaudio.h"
#include <QMap>
#ifdef LDDECODE_HAVE_AUDIO
#include "audioengine.h"
#include "waveformpanel.h"
#include "audioconfigdialog.h"
#include "efmdecoding.h"
#include "sidecaraudio.h"
#endif
#include "videofilter.h"
#include "videofilterdialog.h"
#include "appearancemenus.h"
#include "theme.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Write the window of File > Source information to a PNG file (for documentation and tests); false when no source is open
    bool saveSourceInformationPicture(const QString &path);
    // How the source given on the command line is shown when it is open (set before the window is made): the chroma decoder on, a view (0 frame, 1 split,
    // 2 field, 3 deinterlaced; -1 as usual), the aspect (0 SAR, 1 DAR; -1 as usual) and the zoom
    struct StartView {
        bool chroma = false;
        qint32 view = -1;
        qint32 aspect = -1;
        double zoom = 0.0;          // the zoom (0.5 the field height, 1 the original size...; 0 as usual)
    };
    static StartView startView;
    // streamInput: video piped in (inputFilenameParam is then "-") rather than a file
    explicit MainWindow(QString inputFilenameParam, const TbcSource::StreamInput *streamInput = nullptr,
                        QWidget *parent = nullptr);
	TbcSource& getTbcSource();
    ~MainWindow();

private slots:
    // Menu bar handlers
    void on_actionExit_triggered();
    void on_actionOpen_TBC_file_triggered();
    void on_actionReload_TBC_triggered();
    void on_actionSave_Metadata_triggered();
    void on_actionSource_information_triggered();
    void on_actionLine_scope_triggered();
    void on_actionVectorscope_triggered();
    void on_actionAbout_ld_analyse_triggered();
    void on_actionVBI_triggered();
    void on_actionDropout_analysis_triggered();
    void on_actionVisible_Dropout_analysis_triggered();
    void on_actionSNR_analysis_triggered();
    void on_actionWhite_SNR_analysis_triggered();
    void on_actionSave_frame_as_PNG_triggered();
    void on_actionZoom_In_triggered();
    void on_actionZoom_Out_triggered();
    void on_actionZoom_1x_triggered();
    void on_actionZoom_2x_triggered();
    void on_actionZoom_3x_triggered();
    void on_actionZoom_fieldHeight_triggered();
    void on_actionClosed_Captions_triggered();
    void on_actionVideo_parameters_triggered();
    void on_actionChroma_decoder_configuration_triggered();
    void on_actionKeep_decoder_settings_triggered();
    void on_actionToggleChromaDuringSeek_triggered();

    // Media control frame handlers
    void on_previousPushButton_clicked();
    void on_nextPushButton_clicked();
    void on_previousPushButton_pressed();
    void on_previousPushButton_released();
    void on_nextPushButton_pressed();
    void on_nextPushButton_released();
    void on_endPushButton_clicked();
    void on_startPushButton_clicked();
    void on_posNumberSpinBox_editingFinished();
    void on_posHorizontalSlider_valueChanged(int value);
    void on_posHorizontalSlider_sliderPressed();
    void on_posHorizontalSlider_sliderReleased();
    void on_videoPushButton_clicked();
    void on_aspectPushButton_clicked();
    void on_dropoutsPushButton_clicked();
    void on_sourcesPushButton_clicked();
    void on_viewPushButton_clicked();
    void on_fieldOrderPushButton_clicked();
    void on_zoomInPushButton_clicked();
    void on_zoomOutPushButton_clicked();
    void on_originalSizePushButton_clicked();
    void on_mouseModePushButton_clicked();
    //void on_autoResizeButton_clicked();
	void on_toggleAutoResize_toggled(bool checked);
	void on_actionResizeFrameWithWindow_toggled(bool checked);

    // Miscellaneous handlers
    void scopeCoordsChangedSignalHandler(qint32 xCoord, qint32 yCoord);
    void vectorscopeChangedSignalHandler();
    void onSliderDebounceTimeout();
    void onDragPauseTimeout();
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void videoParametersChangedSignalHandler(const LdDecodeMetaData::VideoParameters &videoParameters);
    void chromaDecoderConfigChangedSignalHandler();

    // Tbc Source signal handlers
    void on_busy(QString infoMessage);
    void on_finishedLoading(bool success);
    void on_finishedSaving(bool success);
	
	// UI handler
	void resize_on_aspect(int passesLeft = 3);
	void resizeForZoom();

private:
    Ui::MainWindow *ui;

    // Dialogues
    OscilloscopeDialog* oscilloscopeDialog;
    VectorscopeDialog* vectorscopeDialog;
    AboutDialog* aboutDialog;
    VbiDialog* vbiDialog;
    DropoutAnalysisDialog* dropoutAnalysisDialog;
    DropoutAnalysisDialog* visibleDropoutAnalysisDialog;
    SnrAnalysisDialog* blackSnrAnalysisDialog;
    SnrAnalysisDialog* whiteSnrAnalysisDialog;
    BusyDialog* busyDialog;
    ClosedCaptionsDialog *closedCaptionDialog;
    VideoParametersDialog *videoParametersDialog;
    ChromaDecoderConfigDialog *chromaDecoderConfigDialog;

    // Class globals
    Configuration configuration;
    QLabel sourceVideoStatus;
    QLabel fieldNumberStatus;
    QLabel vbiStatus;
    QLabel timeCodeStatus;
    TbcSource tbcSource;
    bool displayAspectRatio;
	bool autoResize = true;
	qint64 zoomResizeUntil = 0;
	bool resizeFrameWithWindow = true;
    // The panel of View > Source information: a dock on a side of the window, that can be detached from it
    class SourceInfoDialog *m_sourceInfo = nullptr;
    QDockWidget *m_sourceDock = nullptr;
    bool m_dockAdded = false;       // the window was made wider for the panel
    // The Track menu, next to File: the video tracks of an LDX file that holds several
    QMenu *m_trackMenu = nullptr;
    QActionGroup *m_trackGroup = nullptr;
    QString m_trackMenuFor;
    QString m_stackContext;         // the stack (a .stack file) whose sources the Track menu lists
    void updateTrackMenu();
    void refreshSourceInfo();
    qint32 lastScopeLine;
    qint32 lastScopeDot;
    qint32 currentFieldNumber, currentFrameNumber;
    double scaleFactor;
    QPalette buttonPalette;

    // Colour theme and widget style (View > Theme, View > Style)
    AppearanceMenus *appearance = nullptr;
    QString lastFilename;
    
    // Slider debouncing
    QTimer* sliderDebounceTimer;
    QTimer* dragPauseTimer;
    QTimer* resizeTimer;
    qint32 pendingSliderValue;
    bool sliderDragging;
    
    // Chroma toggle during seek
    bool chromaSeekMode;
    bool originalChromaState;
    QTimer* seekTimer;

    // Video playback: the controller is the clock, MainWindow shows what falls due
    PlaybackController *playback;
    PlaybackRenderer *renderer;
    // Another program shows the picture (Config > External renderer): a command line that is given the video, optionally drawing in a widget of this window
    ExternalRenderer *externalRenderer = nullptr;
    VlcRenderer *vlcRenderer = nullptr;
    QWidget *externalHost = nullptr;
    void setupExternalRenderer();
    // Whether another program draws the picture in the window (the area of the picture of ld-analyse is not shown then)
    bool externalShownInWindow() const { return externalHost && externalHost->isVisible(); }
    QSizeF externalPictureSize;        // the shape of the picture that another program shows (the window is sized to it by the zoom buttons and at the opening)
    void setExternalRendererOn(bool on);
    void applyRendererSettings(const RendererSettings &settings);
    RendererSettings rendererSettings;
    // The scopes are made in a thread of their own (see ScopeUpdater): what they ask of the source does not hold up the window
    ScopeUpdater *scopeUpdater = nullptr;
    TbcSource::RenderSettings scopeSettings;
    quint32 scopeSettingsGeneration = 0;
    bool scopeSettingsValid = false;
    void requestScopes(bool line, bool vector);
    void scopesReady();
    VideoFilter videoFilter;
    VideoFilterSettings videoFilterSettings;
    VideoFilterDialog *videoFilterDialog = nullptr;
    qint32 lastFilteredPosition = -1;
    bool deinterlacedView = false;     // the view button's Deinterlaced mode: a frame through the chosen deinterlacer
    QString updateVideoFilterGraph();
    QPushButton *filtersPushButton = nullptr;     // the master switch of the filters
    QAction *actionFilters = nullptr;
    bool filtersEnabled = false;
    void setFiltersEnabled(bool enabled);
    void updateFiltersButton();
    void updateFieldOrderVisibility();
    QAction *actionFieldOrder = nullptr;
    void saveVideoFilterConfig();
    void setupVideoFilter();
    void applyVideoFilter(const VideoFilterSettings &settings);
    bool filterImage(QImage &image, qint32 displayWidth, qint32 displayHeight);
    // The frames around a frame, rendered as it is, for deinterlacing a picture that is not playing
    std::unique_ptr<TbcSource> contextSource;
    quint32 contextGeneration = 0;
    QMap<qint32, QImage> contextImages;
    QImage contextImage(qint32 frame);
    void resetContext();
    quint32 renderGeneration = 0;
    bool firstImageShown = false;
    qint32 playbackStartPosition = 0;
    qint32 playbackFirstPosition = 1, playbackLastPosition = 1;
    void playbackLooped();
    qint32 playbackDue = 0;
    void showRenderedImage();
    // A stream (live input): count what has arrived, and keep the controls and playback to it
    QTimer *liveTimer = nullptr;
    // The frame view at field rate while playing (a trick of the playback, see actionWeave)
    bool weaveActive = false;
    QAction *actionVideoFilter = nullptr;
    void buildConfigMenu();
    // Seeking by the keyboard (the keys of a jog and a shuttle) and the keys of the program that can be changed
    QMenu *playbackMenu = nullptr;
    QTimer *scanTimer = nullptr;
    QElapsedTimer scanClock;
    double scanSpeed = 0.0;               // times the normal speed, negative backward; 0: not scanning
    double scanRemainder = 0.0;
    bool scanChromaSuppressed = false;
    QHash<QAction *, QList<QKeySequence>> shortcutDefaults;
    QAction *actionKeyboardShortcuts = nullptr;
    // The remote control (in a window of its own, or over the picture in the full screen), the numbers of the disc over the picture, and what they work with
    QVector<QAction *> remoteActions;      // (the actions of the keys: they are in no menu, and are in the list of the shortcuts)
    RemoteWidget *remote = nullptr;
    QDialog *remoteWindow = nullptr;
    PinTitleBar *remoteTitleBar = nullptr;
    InfoPanel *infoPanel = nullptr;
    QAction *actionRemote = nullptr;
    QAction *actionInfoDisplay = nullptr;
    QAction *actionFullScreen = nullptr;
    RemoteKeypad keypad;
    double multiSpeed = 2.0;              // the speed of the keys of direction (times the normal speed)
    double shuttleSpeedNow = 0.0;
    bool efmByDefault = false;            // (the decoding being started is the one that opening a capture asks for: see loadAudio)
    bool speedFromRemote = false;         // the speed of the playback is one that the remote (the shuttle, the arrows) set: it goes back to normal when the playback stops
    qint32 memoryFrame = -1;              // the place that one-shot memory keeps
    qint32 repeatStartFrame = -1, repeatEndFrame = -1;     // the part that is repeated (A and B)
    bool stillWithSound = false;
    QString searchMessage;                // what the display says for a moment (not found...)
    QTimer *searchMessageTimer = nullptr;
    bool fullScreenOn = false;
    bool fullScreenWasMaximized = false;
    bool overlaysHiddenNow = false;
    bool remoteWasOn = false;
    bool infoWasOn = false;
    QString centralStyleBefore;
    bool chromaBeforeFull = false;
    TbcSource::ViewMode viewBeforeFull = TbcSource::ViewMode::FRAME_VIEW;
    bool deinterlacedBeforeFull = false;
    QString remoteSource;                 // (the capture the memory and the repeat of the remote are of)
    // The bar of the position at the bottom of the picture in the full screen (it goes away with the remote)
    QFrame *seekPanel = nullptr;
    SeekBar *seekBar = nullptr;
    QToolButton *seekPlayButton = nullptr;
    QLabel *seekTimeLabel = nullptr;
    QLabel *seekTotalLabel = nullptr;
    QTimer *scrubTimer = nullptr;
    ChapterMarks *sliderMarks = nullptr;      // (the marks of the chapters on the slider of the window, and on the bar of the full screen)
    ChapterMarks *seekMarks = nullptr;
    void updateChapterMarks();
    // The picture stop codes of a CAV disc: the playback pauses at one (Playback menu)
    QAction *actionStopCodes = nullptr;
    bool lastFrameHadStop = false;
    void checkStopCode();
    qint32 scrubValue = 0;
    double scaleBeforeFull = 1.0;
    void layoutSeekPanel();
    void updateSeekPanel();
    bool eventFilter(QObject *watched, QEvent *event) override;
    void setViewState(TbcSource::ViewMode mode, bool deinterlaced);
    void applyStartView();
    bool startViewApplied = false;
    QTimer *cursorPoll = nullptr;         // (the mouse is looked at while the picture fills the screen, to show the overlays when it moves)
    QPoint lastCursor;
    bool fitWasOn = false;
    QVector<QWidget *> hiddenInFullScreen;
    QTimer *overlayTimer = nullptr;
    void setupRemote();
    void setupSeekPanel();
    void updateRemote();
    void updateInfoPanel();
    void remoteSearch(bool asFrame);
    void showChapterList();
    void refreshChapterList();
    ChapterListDialog *chapterListDialog = nullptr;
    void seekToFrame(qint32 frame);
    void skipChapter(qint32 direction);
    void moveAt(double speed);
    void applyPlaybackSpeed(double speed);
    void endStill();
    void toggleStillWithSound();
    void toggleMemory();
    void markRepeat(bool endPoint);
    void clearRepeat();
    void toggleDigitalAnalog();
    void chooseAudioTrack(qint32 index);
    void setFullScreen(bool on);
    void showOverlays();
    void hideOverlays();
    void pollCursor();
    void keyPressEvent(QKeyEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    QString droppedCapture(const QMimeData *data);
    void setupSeekActions();
    qint32 seekPosition();
    qint32 seekLast();
    qint32 seekFirst();
    qint32 seekUnitsPerSecond();
    void seekTo(qint32 position);
    void seekBy(qint32 units);
    void startScan(double speed);
    void stopScan();
    void scanTick();
    void shuttle(qint32 direction);
    void shuttleStop();
    QVector<ShortcutCommand> shortcutCommands();
    void captureShortcutDefaults();
    void applyStoredShortcuts();
    void showShortcuts();
    QAction *actionWeave = nullptr;
    void updateLive();
    void updateLiveControls();
    void updateLiveGraphs();
    // A monitor (--monitor): show the newest frame that has come, while the one on show is the newest; keep what is gone through
    void updateMonitor(bool ended);
    void applyMonitorLayout();
    // The width the labels of the buttons are chosen by: that of the window, less what the controls of the sound of a monitor take of its bar
    qint32 layoutWidth() const;
    void refreshButtonLabels();
    void fitMonitorButtons();
    // The highlight of the Dropouts button: lit when the dropouts are shown
    void applyDropoutHighlight(bool lit);
    bool dropoutLit = false;
    QWidget *monitorAudioControls = nullptr;   // the controls of the sound of a monitor, in its bar (null when it is not one)
    QPushButton *fieldHeightButton = nullptr;     // (the zoom to field height, in the bar of a monitor)
    void arrangeMonitorBar();
    QHBoxLayout *monitorSecondRow = nullptr;      // (the second line of the bar of a monitor, when it is folded)
    bool monitorBarFolded = false;
    qint32 monitorOneLineWidth = 0;               // (the width of that bar on one line, measured when it was)
    double shownPictureWidth = 0.0;               // the width of the picture on show, before the zoom
    qint32 monitorNewest = 0;              // the newest frame that was shown as the newest
    QTimer *snrFileTimer = nullptr;        // refreshes the SNR graphs while a file is measured from its video
    void setFileSnrMeasuring(bool measuring);
    void updateFileSnrGraphs();
    qint32 liveGraphTick = 0;
    QPushButton *playPushButton;
    QAction *actionPlayPause;
    QAction *actionLoop;
    QActionGroup *speedActions;
    QAction *speedNormalAction = nullptr;
    QAction *speedSeparator = nullptr;
#ifdef LDDECODE_HAVE_AUDIO
    // The audio that plays with the video, and its waveform under it (shown when the capture has audio)
    AudioEngine *audio = nullptr;
    WaveformPanel *waveform = nullptr;
    QAction *actionWaveform = nullptr;
    bool waveformWanted = true;
    AudioConfigDialog *audioConfig = nullptr;
    QAction *actionAudioConfig = nullptr;
    void showAudioConfig();
    void updateAudioStatistics();
    QTimer *audioStatsTimer = nullptr;
    QString efmSourceName();
    void stopEfmDecoders();
    void showWaveform(bool shown);
    // A live input's other tracks: its audio (a growing file read as the waveform and the sound) and its EFM (kept, and given to the decoders)
    std::shared_ptr<AudioRing> liveAnalogue;        // (the last part of the audio of a live input: a ring)
    std::unique_ptr<EfmByteRing> liveEfm;           // (the last part of its EFM)
    QTimer *liveAudioTimer = nullptr;
    QMap<quint32, QString> liveKinds;
    quint32 livePcmTrack = 0;
    qint32 livePcmBits = 16;
    double livePcmRate = 44100.0;
    qint64 liveEfmFed[2] = { 0, 0 };
    QVector<QPair<qint64, qint64>> liveEfmIndex;      // (byte in the file of the EFM kept, time in the capture) for each piece of EFM that came
    qint64 liveEfmBytes = 0;
    bool liveEfmStartPending[2] = { false, false };
    bool livePcmStartSet = false;
    QString audioLoadedKey;      // what loadAudio loaded: a source (a file, or the live input) is loaded once
    // The audio of a stack, by what the sources give (analogue, digital, mix, imported: see StackAudio), made when it is chosen
    class StackAudio *stackAudios[4] = { nullptr, nullptr, nullptr, nullptr };
    struct StackEfmJob {
        QString file;                   // the EFM that is decoded for a stack
        QString pcm;                    // its audio, when it is decoded
        bool done = false;
        EfmDecoding *decoder = nullptr;
        QVector<QPair<QPointer<StackAudio>, qint32>> waiters;      // who asked for it (the audio of the stack, and which source)
    };
    QMap<QString, StackEfmJob *> stackEfmJobs;
    QStringList stackEfmQueue;
    bool stackEfmBusy = false;
    void loadStackAudio();
    void unloadStackAudio();
    void decodeStackEfm(StackAudio *owner, qint32 source, const QString &efmFile);
    void runStackEfm();
    void loadLiveAudio();
    void pollLiveTracks();
    void feedLiveEfm();
    void applyWaveformDensity(qint32 density);
    void startEfmDecoding(qint32 decoder, bool noTimecodes, bool conceal, bool pad, bool select = true);
    void startSidecars(const QStringList &files);
    void stopSidecars();
    QList<AudioFileDecoding *> sidecarDecodings;
    EfmDecoding *efmDecoders[2] = { nullptr, nullptr };
    void saveImportedAudio(const QVector<qint16> &samples, double sampleRate, const QString &name);
    void setupAudio();
    void loadAudio();
    void unloadAudio();
    bool audioStart(qint32 position);
    bool audioStartAt(double videoSeconds);
    void audioFollowVideo(double videoSeconds);
    void audioStop();
    void updateAudioPlayhead();
    void waveformSeek(double seconds);
    // A monitor: the sound is heard once frames have come one after the other for a moment (a program that plays the video), with the picture, and is silent when
    // they stop
    void updateMonitorSound(qint32 newest, bool frameCame);
    QElapsedTimer monitorSoundClock;           // since the sound was last moved to its place
    bool monitorSoundSilent = false;           // (the card is given silence, and kept running)
    double monitorBehind = 0.0;                // how far the sound heard is from its place, over a fifth of a second (seconds, + behind)
    QElapsedTimer monitorLastFrame;            // since the newest frame came
    qint32 monitorRunFrames = 0;               // the frames that came one after the other (no gap of more than 200 ms)
    double positionSeconds(qint32 position);
#endif
    void setPlaybackOptionsVisible(bool visible);
    void setupPlayback();
    void togglePlayback();
    void pausePlayback();
    void playbackPositionDue(qint32 position);
    void updatePlaybackState(bool playing);
    void updatePlayButtonIcon();
    bool playbackShowsPause = false;

    // Update GUI methods
    void setGuiEnabled(bool enabled);
    void resetGui();
    void updateGuiLoaded(bool newSource = true);
    void updateGuiUnloaded();
    void updateAspectPushButton();
    void updateSourcesPushButton();
    void setViewValues();
    void setCurrentFrame(qint32 frame);
    void setCurrentField(qint32 field);
    void sanitizeCurrentPosition();

    // Analysis graphs and colour theme
    void updateGraphs();
     void refreshAfterAppearanceChange(bool updateGraphData);
    void customizeTheme();

	// Image display methods
    void showImage();
    void updateImage();
    qint32 getAspectAdjustment();
    QImage activeAreaOf(const QImage &image);
    double displayedWidth(const QImage &image);
    void updateImageViewer();
    void hideImage();
    void resizeFrameToWindow();
    void enterChromaSeekMode(QPushButton* button);
    void exitChromaSeekMode(QPushButton* button);

    // TBC source signal handlers
    void loadTbcFile(QString inputFileName);
    void updateOscilloscopeDialogue();
    void updateVectorscopeDialogue();
    void mouseScanLineSelect(qint32 oX, qint32 oY);
	void resizeEvent(QResizeEvent *event);
};

#endif // MAINWINDOW_H
