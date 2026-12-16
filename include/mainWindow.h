/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QProgressDialog>
#include <QSplitter>
#include <QTableView>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QComboBox>
#include <QTimer>
#include <QHash>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "qsoListModel.h"
#include "qsoRecord.h"
#include "rigInterface.h"
#include "flrigClient.h"
#include "hamlibClient.h"
#include "mockedRigClient.h"
#include "winKeyerClient.h"
#include "bandMapWidget.h"
#include "qsoEditDialog.h"
#include "qrzcqApi.h"
#include "qrzApi.h"
#include "stationInfo.h"
#include "cwMemory.h"
#include "ssbMemory.h"
#include "memoryRole.h"
#include "rateWidget.h"
#include "nextSerialWidget.h"
#include "wsjtxListener.h"
#include "../src/utils/tuneAwayTracker.h"
#include "net/cloudStorageTypes.h"

namespace clx::net {
class ClxSnapshot;
class HttpServer;
}

class CloudStorageProvider;

struct EntryPanelWidgets {
    QPushButton *freqModeButton = nullptr;
    QLineEdit *callEdit = nullptr;
    QLineEdit *exchangeEdit = nullptr;
    QMap<QString, QLineEdit*> exchangeFields;
    QList<QLineEdit*> entryFieldOrder;
    QPushButton *logButton = nullptr;
    QPushButton *clearButton = nullptr;
    QPushButton *qrzButton = nullptr;
    QPushButton *offButton = nullptr;
    QPushButton *runButton = nullptr;
    QPushButton *spButton = nullptr;
    QGroupBox *entryGroup = nullptr;
    QHBoxLayout *entryLayout = nullptr;
    QLabel *returnToDockLabel = nullptr;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    
    void loadLogFile(const QString& filename);
    void setTestMode(bool testMode) { m_testMode = testMode; }

    // Get session station callsign (from loaded log or Settings)
    QString getSessionCallsign() const;

    // Public method for self-test

private slots:
    void onNewLog();
    void onOpenLog();
    void onSaveLog();
    void onSaveLogAs();
    void onExportAdif();
    void onImportAdif();
    void onExit();
    
    void onRigControl();
    void onRigConnected();
    void onRigDisconnected();
    void updateRigStatusLabel();
    void updateRstDefaults(const QString& oldMode, const QString& newMode,
                           QMap<QString, QLineEdit*>& exchangeFields);
    void onUpdateRigDisplay();
    void onRigBackendChanged(const QString& backend);
    void onRigConnectedR();
    void onRigDisconnectedR();
    void onUpdateRigDisplayR();
    void onRigBackendChangedR(const QString& backend);
    void onToggleSo2r(bool enabled);
    void onEditSsbMemories();
    void onSsbKeyingSetup();
    void onWsjtxQsoReceived(const WsjtxQsoData& data);
    void onQsyBack();
    
    void onCallChanged(const QString& text);
    void onModeChanged(int index);
    void onExchangeChanged(const QString& text);
    void onLogQso();
    void onQrzLookup();
    void onQrzcqSessionObtained(const QString& token);
    void onQrzcqSessionError(const QString& error);
    void onQrzcqCallsignFound(const QrzcqCallsignData& data);
    void onQrzcqCallsignNotFound(const QString& callsign);
    void onQrzcqLookupError(const QString& error);

    void onQrzSessionObtained(const QString& token);
    void onQrzSessionError(const QString& error);
    void onQrzCallsignFound(const QrzCallsignData& data);
    void onQrzCallsignNotFound(const QString& callsign);
    void onQrzLookupError(const QString& error);
    
    void onFreqModeButtonClicked();
    void onCWWindow();
    void onEditCWMemories();
    void onRecalculateScore();
    void onContestSetup();
    void onOperatorCallDialog();
    void onExportCabrillo();
    void onCreateSummarySheet();
    void onToggleOnlineScoring(bool enabled);
    void onPostScore();
    void onScorePostSuccess(const QString& timestamp);
    void onScorePostFailed(const QString& error);
    void onScorePostAuthFailed();
    void onAbout();
    void onColumnResized(int logicalIndex, int oldSize, int newSize);
    void onPropagationDataReceived(int sfi, int aIndex, int kIndex);
    void fetchNoaaPropagation();
    void onNoaaPropagationReply(QNetworkReply* reply);
    void onDxSpotClicked(const QString& callsign, double frequency, const QString& mode);
    void onSpotLastQso();
    void onToggleDxCluster(bool checked);
    void onToggleCwConsole(bool checked);
    void onToggleScoreWidget(bool checked);
    void onToggleScpWidget(bool checked);
    void onToggleSsbMemoriesWidget(bool checked);
    void onToggleMultiplierWidget(bool checked);
    void onToggleRateWidget(bool checked);
    void onToggleNextSerialWidget(bool checked);
    void onShowMultipliers();
    void onResetWidgetPositions();
    void onToggleFlrigDebug(bool checked);
    void onToggleContestEngineDebug(bool checked);
    void onToggleContestSelectDialogDebug(bool checked);
    void onToggleDxccDatabaseDebug(bool checked);
    void onToggleDxClusterDebug(bool checked);
    void onToggleScpDebug(bool checked);
    void onToggleMultiplierWidgetDebug(bool checked);
    void onToggleCallsignLookupDebug(bool checked);
    void onShowDebugLogViewer();
    void onDownloadCtyDat();
    void onDownloadScp();
    void checkDataFileStaleness();
    void onManageCallHistory();
    void onImportCallHistory();
    void onScpDialog();
    void onPreferences();
    void applyFontSettings();
    void onQsoDoubleClicked(const QModelIndex& index);
    void onQsoContextMenuRequested(const QPoint& pos);
    void onEditQso();
    void onDeleteQso();
    void onDupeFlashTimeout();
    void onSsbMemoryTriggered(int memoryNumber, const QString& text);
    void onCwMemoryTriggered(int fKey, const QString& text);
    void onToggleRunSP();
    void onToggleMemoryType();
    void onQsoEntryReturn();
    void onTtsFinished();
    void onTtsError(const QString& error);

    // Band map
    void onSpotReceived(const SpotData &spot);
    void onToggleBandMap(bool checked);

    // CW Decoder lifecycle + click-fill slots (SPEC-005)
    void spawnOrRefreshCwDecoders();
    void onAudioConfigChanged(bool isRightRadio);
    void onDecoderCallClicked(const QString& callsign, int binIndex);
    void onDecoderRstClicked(const QString& rst, int binIndex);
    // Called by internal CW-send paths to mute the owning radio's decoder.
    void notifyInternalCwSend(bool isRightRadio, int textChars, int sendWpm);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    // Run / S&P operating mode (declared early for use in method signatures)
    enum class RunMode { Off, Run, SP };

    void setupUi();
    void setupDocks(QSplitter* mainSplitter);
    void setupMenus();
    void createConnections();
    void createBandMapDock();
    void installRedockOnMinimize(QDockWidget* dock);
    ContactStatus resolveSpotStatus(const QString &callsign);
    void updateBandMapRange(double freqKHz);
    void loadQsosIntoModel(const QList<QsoRecord>& qsos, QProgressDialog* progressDialog);
    // Cabrillo export for Contest > Generate Cabrillo log (asks where to save after
    // the header window) and File > Export (fileName already chosen there).
    void exportCabrillo(const QString& chosenFileName = QString());

    // Cloud storage (specs/005-cloud-storage). Implemented in mainWindowCloud.cpp.
    // The local file is always the primary store; cloud is a background BACKUP that
    // mirrors every local save to the configured provider(s).
    void loadLogFromPath(const QString& fileName);  // shared load path
    bool writeCurrentLogToFile(const QString& path, QString& errorOut);
    // Open-source chooser: local vs a configured cloud provider. False if cancelled.
    bool chooseOpenSource(const QVector<CloudProviderConfig>& providers,
                          bool& useLocalOut, CloudProviderType& chosenOut);
    void openLogFromCloud(CloudProviderType type);        // prompts for a local destination
    void syncToCloudProviders(const QString& localPath);  // background backup after a local save
    CloudStorageProvider* makeCloudProvider(CloudProviderType type);

    void applyRestrictedModeFromUserPrompts();
    void promptForMissingUserPrompts();
    bool isFieldVisible(const QString& columnName) const;
    // Refresh the next-serial display - " - Next S/N: N" on the entry dock
    // title(s) and the Next S/N panel - from the QSO count; plain titles and
    // "--" when the contest sends no serial number.
    void updateNextSerialDisplay();
    void loadCWMemories();
    void loadSsbMemories();
    void updateMemoryTypeLabel();
    void flashDupeWarning();
    void applySentExchange(QsoRecord& qso, const QString& serialSent, int nextSerial, bool logToDebug);
    void checkEntryDupe(const QString& callsign, double freq, const QString& mode, bool clearIfNotDupe);
    void recheckEntryDupeForExchange(bool isRadioR);
    
    void clearEntryForm();
    void clearEntryFormR();
    // Tune-away: wipe/park the unlogged entry, or restore a parked one, for
    // a rig frequency poll on radio L or R (see TuneAwayTracker).
    void handleTuneAway(bool isRadioR, double freqKhz);
    // Tell radio L/R's tune-away tracker the call field changed.
    void noteCallEditForTuneAway(bool isRadioR, const QString& text, bool typedByOperator);
    QWidget* createEntryPanel(EntryPanelWidgets& widgets, const QString& radioLabel);
    void wireEntryPanelConnections(EntryPanelWidgets& widgets, bool isRadioR);
    void switchActiveRadio();
    void updateActiveRadioIndicator();
    RigInterface* activeRigClient() const;
    // Resolves the CW keyer for the active radio: its WinKeyer if configured
    // and connected, otherwise the active rig client.
    CwKeyerInterface* activeKeyer() const;
    // (Re)create per-radio WinKeyer clients from settings; auto-connect those
    // marked for it. Safe to call repeatedly (tears down existing first).
    void setupCwKeyers();
    // Point the CW console at the active rig (for identity/decoder mute) and
    // the active keyer (for sending).
    void updateCwConsoleRouting();
    double activeFrequency() const;
    QString activeMode() const;
    int activeWpm() const;
    QLineEdit* activeCallEdit() const;
    QLineEdit* activeExchangeEdit() const;
    QMap<QString, QLineEdit*>& activeExchangeFields();
    QList<QLineEdit*>& activeEntryFieldOrder();
    RunMode activeRunMode() const;
    void setActiveRunMode(RunMode mode);
    void enableSo2r();
    void disableSo2r();
    void createRadioRRigClient();
    void destroyRadioRRigClient();
    void preSaveCall();
    void triggerMemoryByRole(MemoryRole role);
    int findMemoryIndexByRole(MemoryRole role) const;
    bool validateRunSPRoles(RunMode mode);
    void updateRunSPButtons();
    QMap<QString, QString> getExchangeFieldsForQso();
    QString getDupeQsoDetails(const QString& callsign, const QList<QsoRecord>& allQsos);
    void updateWindowTitle();
    bool maybeSave();
    void updateCallHistory();
    void updateScpWidgetMenuText();
    void saveWindowGeometry();
    void restoreWindowGeometry();
    void restoreColumnWidths();
    void savePanelState();
    void restorePanelState();
    QString freq2Mode(double freqMHz);
    bool loadContestDefinition(const QString& filePath, bool restoreStationClass = true);
    void initCallsignLookup();   // Set up active lookup API from Settings
    void triggerAutoLookup(const QString& callsign);  // Use active service
    void applyPendingStationInfo(QsoRecord& qso, const QString& callsign);
    void updateQsoEntryFields();
    void updateLogHeaders();
    bool isSemanticVersionEqual(const QString& v1, const QString& v2);
    QString generateSummaryString();  // Helper: generates summary and returns as QString
    void generateSummaryToDebugLog();

    // Crash-recovery backup
    void initializeBackup();
    void writeBackup();
    void removeBackup();
    void checkForCrashBackups();
    void resetBackupState();
    static QString sanitizeForFilename(const QString& s);
    
    // UI Components
    QLineEdit *m_callEdit;
    QLineEdit *m_exchangeEdit;
    QPushButton *m_logButton;
    QPushButton *m_clearButton;
    QPushButton *m_qrzButton;
    QLabel *m_returnToDockLabel;
    QTableView *m_qsoTable;
    
    QLabel *m_statusLabel;
    QWidget *m_filterBar;
    QLineEdit *m_filterEdit;
    class QShortcut *m_filterShortcut;
    QPushButton *m_freqModeButton;
    QLabel *m_contestNameLabel;
    QPushButton *m_memoryTypeLabel;
    QLabel *m_qsoCountLabel;
    QLabel *m_rigStatusLabel;
    QLabel *m_wpmLabel;
    QLabel *m_propagationLabel;
    QNetworkAccessManager *m_noaaNetworkManager;
    QTimer *m_noaaPropagationTimer;
    bool m_noaaPropagationReceived;
    
    // QSO entry docks (floatable, bottom area only)
    class QDockWidget *m_entryDock;       // Radio L (or single radio)
    class QDockWidget *m_entryDockR = nullptr;  // Radio R (SO2R only)
    EntryPanelWidgets m_entryWidgets;     // Radio L widgets
    EntryPanelWidgets m_entryWidgetsR;    // Radio R widgets

    // Right side panels (now as dock widgets)
    class DxClusterPanel *m_dxClusterPanel;
    class QDockWidget *m_dxClusterDock;
    class CWWindow *m_cwConsole;
    class QDockWidget *m_cwConsoleDock;
    class ScoreWidget *m_scoreWidget;
    class QDockWidget *m_scoreDock;
    class ScpWidget *m_scpWidget;  // ScpWidget IS a QDockWidget
    class QDockWidget *m_scpDock;   // Pointer to m_scpWidget for consistency
    class SsbMemoriesWidget *m_ssbMemoriesWidget;  // SsbMemoriesWidget IS a QDockWidget
    class MultiplierWidget *m_multiplierWidget;
    class QDockWidget *m_multiplierDock;
    RateWidget *m_rateWidget;
    class QDockWidget *m_rateDock;
    NextSerialWidget *m_nextSerialWidget = nullptr;
    class QDockWidget *m_nextSerialDock = nullptr;
    class QSplitter *m_mainSplitter;
    class QSplitter *m_rightPanelSplitter;

    // Band map
    class BandMapWidget *m_bandMapWidget = nullptr;
    QAction *m_bandMapWidgetAction = nullptr;

    // CW Decoder widgets (SPEC-005) - one per radio when audio device configured
    class CwDecoderWidget *m_cwDecoderLeft = nullptr;
    class CwDecoderWidget *m_cwDecoderRight = nullptr;
    QAction *m_cwDecoderLeftAction = nullptr;
    QAction *m_cwDecoderRightAction = nullptr;

    // Menu actions for toggleable panels
    QAction *m_floatEntryAction;
    QAction *m_dxClusterAction;
    QAction *m_cwConsoleAction;
    QAction *m_scoreWidgetAction;
    QAction *m_scpWidgetAction;
    QAction *m_ssbMemoriesWidgetAction;
    QAction *m_multiplierWidgetAction;
    QAction *m_rateWidgetAction;
    QAction *m_nextSerialWidgetAction = nullptr;
    QAction *m_flrigDebugAction;
    QAction *m_contestEngineDebugAction;
    QAction *m_contestSelectDialogDebugAction;
    QAction *m_dxccDatabaseDebugAction;
    QAction *m_dxClusterDebugAction;
    QAction *m_scpDebugAction;
    QAction *m_multiplierWidgetDebugAction;
    QAction *m_callsignLookupDebugAction;
    QAction *m_wsjtxDebugAction;
    QAction *m_cwDecoderDebugAction = nullptr;
    QAction *m_winKeyerDebugAction = nullptr;
    QAction *m_cloudStorageDebugAction = nullptr;
    QAction *m_viewDebugLogAction = nullptr;
    class DebugLogViewer *m_debugLogViewer = nullptr;

    // QSO Entry widgets
    QGroupBox *m_qsoEntryGroup;
    QHBoxLayout *m_qsoEntryLayout;
    
    // Data
    QsoListModel *m_qsoModel;
    QString m_currentFile;
    bool m_isModified;
    bool m_showingLogFileNotFoundDialog;
    bool m_testMode;  // Set when --test-only argument is provided
    bool m_debugLogMode;  // Set when --log argument is provided, triggers auto-summary to debug log
    bool m_firstShow;  // Track first show event for geometry restoration
    bool m_restoringState;  // Block save timer during state restoration
    QMetaObject::Connection m_entryWindowVisConn;  // QWindow::visibilityChanged for floating entry dock
    QHash<QDockWidget*, QMetaObject::Connection> m_floatingDockVisConn;  // Per-dock redock-on-minimize wiring

    // Session station info - loaded from file or defaults to Settings, NOT saved to Settings
    class StationInfo *m_sessionStationInfo;
    
    // Contest definition
    QJsonObject m_contestDefinition;
    QString m_contestFile;
    QMap<QString, QLineEdit*> m_exchangeFields;
    QList<QLineEdit*> m_entryFieldOrder;  // Maintains order of text input fields for Space-to-advance
    QString m_fieldNavigationKeys;  // "space", "tab", or "both" - from contest definition
    class ContestEngine *m_contestEngine;
    class DxccDatabase *m_dxccDatabase;
    class EadxDatabase *m_eadxDatabase = nullptr;
    
    // Rig control - Radio L
    RigInterface *m_rigClient;
    QString m_rigBackend;
    QTimer *m_rigPollTimer;
    QTimer *m_dupeFlashTimer;
    QTimer *m_dockStateSaveTimer;  // Debounce timer for saving dock state
    double m_lastFrequency;
    QString m_lastMode;
    int m_lastWpm;

    // Rig control - Radio R (SO2R)
    RigInterface *m_rigClientR = nullptr;
    QString m_rigBackendR;
    QTimer *m_rigPollTimerR = nullptr;
    double m_lastFrequencyR = 0.0;
    TuneAwayTracker m_tuneAwayL;
    TuneAwayTracker m_tuneAwayR;
    QString m_lastModeR;
    int m_lastWpmR = 0;

    // CW keyer (WinKeyer) - per radio, independent of the CAT backend. Null
    // unless that radio's cwKeyer.source is "winkeyer".
    WinKeyerClient *m_winKeyerL = nullptr;
    WinKeyerClient *m_winKeyerR = nullptr;

    // SO2R state
    enum class ActiveRadio { Left, Right };
    ActiveRadio m_activeRadio = ActiveRadio::Left;
    bool m_so2rEnabled = false;
    QAction *m_so2rAction = nullptr;
    
    // WSJT-X integration
    WsjtxListener *m_wsjtxListener = nullptr;

    // Online score publishing
    class OnlineScoreClient *m_onlineScoreClient;
    QTimer *m_scorePostTimer;
    QAction *m_onlineScoringAction;
    QLabel *m_onlineScoringLabel;
    QLabel *m_onlineScoringSeparator;
    bool m_scorePostInFlight = false;

    // Remote Control - embedded HTTP server + thread-safe snapshot of
    // session state (TODO item 3). Snapshot is populated on score /
    // QSO / rig-state changes; HTTP handlers read from it.
    clx::net::ClxSnapshot* m_clxSnapshot = nullptr;
    clx::net::HttpServer*  m_httpServer  = nullptr;
    void initRemoteControl();
    void registerRemoteRoutes();
    void updateSnapshotStatus();
    void updateSnapshotScore();
    void updateSnapshotRate();
    void updateSnapshotRig(bool rightRadio);
    void updateSnapshotQsos();        // full repopulate on file load
    void updateSnapshotMults();
    QString ensureRemoteControlToken();

    // Callsign lookup APIs
    QrzcqApi *m_qrzcqApi;
    QrzApi   *m_qrzApi;

    // Most recent successful callsign lookup - cleared when QSO is logged
    QString m_pendingLookupCallsign;
    QMap<QString, QString> m_pendingStationInfo;  // ADIF-keyed station metadata

    // SSB Voice Keying
    class TtsManager *m_ttsManager;

    // Contest-specific memories
    QList<CwMemory> m_contestCwMemories;
    QList<SsbMemory> m_contestSsbMemories;
    bool m_useContestMemories = false;

    // Run / S&P operating mode
    RunMode m_runMode = RunMode::Off;       // Radio L
    RunMode m_runModeR = RunMode::Off;      // Radio R

    // QSY Back - index into QSO log for walking back through previous frequencies
    int m_qsyBackIndex = -1;  // -1 = not active, 0+ = index from end of QSO list
    bool m_exchangeSent = false;   // True once Exchange memory has been sent this QSO
    bool m_exchangeSentR = false;  // Radio R
    QPushButton *m_offButton = nullptr;
    QPushButton *m_runButton = nullptr;
    QPushButton *m_spButton = nullptr;

    // UI state saving


    // Crash-recovery backup
    QString m_backupPath;
    bool m_backupEnabled;

    // Context menu
    int m_contextMenuRow;
};

#endif // MAINWINDOW_H
