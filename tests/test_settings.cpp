/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include <QStandardPaths>
#include "../include/settings.h"
#include <QFile>
#include <QDir>

class TestSettings : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void testCallsignStorage();
    void testOperatorNameStorage();
    void testGridSquareStorage();
    void testFlrigSettings();
    void testCwWpmStorage();
    void testTuneAwayLimits();
};

void TestSettings::initTestCase()
{
    // Redirect QStandardPaths to a test-specific location so we don't
    // clobber the user's real settings (operator name, grid, etc.)
    QStandardPaths::setTestModeEnabled(true);
}

void TestSettings::cleanupTestCase()
{
    // Remove the test settings file
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation);
    QFile::remove(configPath + "/ContestLogX/ContestLogX.json");
}

void TestSettings::testTuneAwayLimits()
{
    using Mode = BandPlan::ModeClass;
    Settings& settings = Settings::instance();
    // Defaults
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).clearKhz, 3.0);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).restoreKhz, 1.0);
    for (Mode m : {Mode::Cw, Mode::Digital}) {
        QCOMPARE(settings.getTuneAwayLimits(m).clearKhz, 1.0);
        QCOMPARE(settings.getTuneAwayLimits(m).restoreKhz, 0.3);
    }
    // Each kind of mode is stored on its own
    settings.setTuneAwayLimits(Mode::Cw, {0.8, 0.2});
    QCOMPARE(settings.getTuneAwayLimits(Mode::Cw).clearKhz, 0.8);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Cw).restoreKhz, 0.2);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Digital).clearKhz, 1.0);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).clearKhz, 3.0);
    // The on/off switch doesn't disturb them
    settings.setTuneAwayClearsCall(false);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Cw).clearKhz, 0.8);
    settings.setTuneAwayClearsCall(true);
    // Re-fill never wider than clear, and silly values are bounded
    settings.setTuneAwayLimits(Mode::Phone, {2.0, 5.0});
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).restoreKhz, 2.0);
    settings.setTuneAwayLimits(Mode::Phone, {0.0, 0.0});
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).clearKhz, Settings::kTuneAwayMinClearKhz + 0.0);
    QCOMPARE(settings.getTuneAwayLimits(Mode::Phone).restoreKhz, Settings::kTuneAwayMinRestoreKhz + 0.0);
}

void TestSettings::testCallsignStorage()
{
    Settings& settings = Settings::instance();
    settings.setCallsign("N9OH");
    QCOMPARE(settings.getCallsign(), QString("N9OH"));
}

void TestSettings::testOperatorNameStorage()
{
    Settings& settings = Settings::instance();
    settings.setOperatorName("Test Operator");
    QCOMPARE(settings.getOperatorName(), QString("Test Operator"));
}

void TestSettings::testGridSquareStorage()
{
    Settings& settings = Settings::instance();
    settings.setGridSquare("EN52");
    QCOMPARE(settings.getGridSquare(), QString("EN52"));
}

void TestSettings::testFlrigSettings()
{
    Settings& settings = Settings::instance();
    settings.setFlrigHost("localhost");
    settings.setFlrigPort(12345);
    settings.setFlrigAutoConnect(true);
    
    QCOMPARE(settings.getFlrigHost(), QString("localhost"));
    QCOMPARE(settings.getFlrigPort(), 12345);
    QCOMPARE(settings.getFlrigAutoConnect(), true);
}

void TestSettings::testCwWpmStorage()
{
    Settings& settings = Settings::instance();
    settings.setCwWpm(28);
    QCOMPARE(settings.getCwWpm(), 28);
}

QTEST_MAIN(TestSettings)
#include "test_settings.moc"
