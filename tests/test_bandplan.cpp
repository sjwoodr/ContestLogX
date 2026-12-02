/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include "../src/utils/bandPlan.h"

class TestBandPlan : public QObject
{
    Q_OBJECT

private slots:
    void testFreq2BandHF();
    void testFreq2BandVHF();
    void testFreq2BandMicrowave();
    void testFreq2CabrilloBandHF();
    void testFreq2CabrilloBandVHF();
    void testFreq2CabrilloBandMicrowave();
    void testFreq2CabrilloBand10GHz();
    void testBandEdgesKhz();
    void testLandingFreqKhz();
    void testSsbSideband();
};

void TestBandPlan::testFreq2BandHF()
{
    QCOMPARE(BandPlan::freq2Band(1800.0), QString("160m"));
    QCOMPARE(BandPlan::freq2Band(3750.0), QString("80m"));
    QCOMPARE(BandPlan::freq2Band(7100.0), QString("40m"));
    QCOMPARE(BandPlan::freq2Band(14250.0), QString("20m"));
    QCOMPARE(BandPlan::freq2Band(21100.0), QString("15m"));
    QCOMPARE(BandPlan::freq2Band(28500.0), QString("10m"));
}

void TestBandPlan::testFreq2BandVHF()
{
    QCOMPARE(BandPlan::freq2Band(50000.0), QString("6m"));
    QCOMPARE(BandPlan::freq2Band(144000.0), QString("2m"));
    QCOMPARE(BandPlan::freq2Band(222000.0), QString("1.25m"));
    QCOMPARE(BandPlan::freq2Band(432000.0), QString("70cm"));
}

void TestBandPlan::testFreq2BandMicrowave()
{
    QCOMPARE(BandPlan::freq2Band(902000.0), QString("33cm"));
    QCOMPARE(BandPlan::freq2Band(1270000.0), QString("23cm"));
    QCOMPARE(BandPlan::freq2Band(2350000.0), QString("13cm"));
    QCOMPARE(BandPlan::freq2Band(3400000.0), QString("9cm"));
    QCOMPARE(BandPlan::freq2Band(5800000.0), QString("6cm"));
    QCOMPARE(BandPlan::freq2Band(10100000.0), QString("3cm"));
    QCOMPARE(BandPlan::freq2Band(24100000.0), QString("1.25cm"));
    QCOMPARE(BandPlan::freq2Band(47100000.0), QString("6mm"));
}

void TestBandPlan::testFreq2CabrilloBandHF()
{
    // HF bands should return frequency in kHz as string
    QCOMPARE(BandPlan::freq2CabrilloBand(1800.0), QString("1800"));
    QCOMPARE(BandPlan::freq2CabrilloBand(3750.0), QString("3750"));
    QCOMPARE(BandPlan::freq2CabrilloBand(7100.0), QString("7100"));
    QCOMPARE(BandPlan::freq2CabrilloBand(14250.0), QString("14250"));
    QCOMPARE(BandPlan::freq2CabrilloBand(21100.0), QString("21100"));
    QCOMPARE(BandPlan::freq2CabrilloBand(28500.0), QString("28500"));
}

void TestBandPlan::testFreq2CabrilloBandVHF()
{
    // VHF bands should return band shorthand
    QCOMPARE(BandPlan::freq2CabrilloBand(50000.0), QString("50"));
    QCOMPARE(BandPlan::freq2CabrilloBand(144000.0), QString("144"));
    QCOMPARE(BandPlan::freq2CabrilloBand(222000.0), QString("222"));
    QCOMPARE(BandPlan::freq2CabrilloBand(432000.0), QString("432"));
}

void TestBandPlan::testFreq2CabrilloBandMicrowave()
{
    // Microwave bands should return band shorthand with G suffix
    QCOMPARE(BandPlan::freq2CabrilloBand(902000.0), QString("902"));
    QCOMPARE(BandPlan::freq2CabrilloBand(1270000.0), QString("1.2G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(2350000.0), QString("2.3G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(3400000.0), QString("3.4G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(5800000.0), QString("5.7G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(24100000.0), QString("24G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(47100000.0), QString("47G"));
}

void TestBandPlan::testFreq2CabrilloBand10GHz()
{
    // Specific test for 10 GHz (3cm band)
    // This frequency range is 10000-10500 MHz
    QCOMPARE(BandPlan::freq2CabrilloBand(10100000.0), QString("10G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(10000000.0), QString("10G"));
    QCOMPARE(BandPlan::freq2CabrilloBand(10450000.0), QString("10G"));
}

void TestBandPlan::testBandEdgesKhz()
{
    double start = 0.0, end = 0.0;
    QVERIFY(BandPlan::bandEdgesKhz("20m", start, end));
    QCOMPARE(start, 14000.0);
    QCOMPARE(end, 14350.0);

    QVERIFY(BandPlan::bandEdgesKhz("17m", start, end));
    QCOMPARE(start, 18068.0);
    QCOMPARE(end, 18168.0);

    // Every band freq2Band names has edges that contain the frequency
    for (double khz : {1830.0, 3550.0, 7050.0, 10120.0, 21300.0, 28400.0, 50125.0, 144200.0}) {
        QString band = BandPlan::freq2Band(khz);
        QVERIFY(BandPlan::bandEdgesKhz(band, start, end));
        QVERIFY(khz >= start && khz < end);
    }

    QVERIFY(!BandPlan::bandEdgesKhz("11m", start, end));
}

// Dashboard band buttons land on a usual operating frequency for the rig's
// mode, not the band edge (reviewer: 40 from USB went to 7000.0).
void TestBandPlan::testLandingFreqKhz()
{
    using MC = BandPlan::ModeClass;
    QCOMPARE(BandPlan::landingFreqKhz("40m", MC::Phone),   7200.0);
    QCOMPARE(BandPlan::landingFreqKhz("40m", MC::Cw),      7030.0);
    QCOMPARE(BandPlan::landingFreqKhz("40m", MC::Digital), 7074.0);
    QCOMPARE(BandPlan::landingFreqKhz("20m", MC::Phone),  14250.0);
    QCOMPARE(BandPlan::landingFreqKhz("20M", MC::Phone),  14250.0);   // case-insensitive
    QCOMPARE(BandPlan::landingFreqKhz("11m", MC::Phone),      0.0);
    QCOMPARE(BandPlan::landingFreqKhz("",    MC::Cw),         0.0);

    // Every landing spot is inside the band it belongs to
    double start = 0.0, end = 0.0;
    for (const char *band : {"160m", "80m", "60m", "40m", "30m", "20m", "17m",
                             "15m", "12m", "10m", "6m", "2m"}) {
        QVERIFY2(BandPlan::bandEdgesKhz(band, start, end), band);
        for (MC mc : {MC::Phone, MC::Cw, MC::Digital}) {
            const double khz = BandPlan::landingFreqKhz(band, mc);
            QVERIFY2(khz >= start && khz < end, band);
            QCOMPARE(BandPlan::freq2Band(khz), QString(band));
        }
    }
}

void TestBandPlan::testSsbSideband()
{
    QCOMPARE(BandPlan::ssbSideband(1850.0),  QStringLiteral("LSB"));
    QCOMPARE(BandPlan::ssbSideband(3800.0),  QStringLiteral("LSB"));
    QCOMPARE(BandPlan::ssbSideband(5330.5),  QStringLiteral("USB"));   // 60m
    QCOMPARE(BandPlan::ssbSideband(7200.0),  QStringLiteral("LSB"));
    QCOMPARE(BandPlan::ssbSideband(14250.0), QStringLiteral("USB"));
    QCOMPARE(BandPlan::ssbSideband(28400.0), QStringLiteral("USB"));
    QCOMPARE(BandPlan::ssbSideband(50125.0), QStringLiteral("USB"));
}

QTEST_MAIN(TestBandPlan)
#include "test_bandplan.moc"
