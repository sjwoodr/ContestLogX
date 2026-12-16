/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include "../src/utils/tuneAwayTracker.h"

// "Tune away wipes the call": suggested by NE4RD (Linux in the Ham Shack
// #639) after Sweepstakes - spin the dial off a station you didn't work and
// the call should clear; spin back and it should return.
class TestTuneAway : public QObject
{
    Q_OBJECT

private slots:
    void typedCallWipesBeyond3kHz();
    void narrowModeWipesBeyond1kHz();
    void smallRetuneKeepsCall();
    void tuneBackRestoresEntry();
    void restoreNeedsEmptyCallField();
    void upperCasePassIsNotAProgrammaticFill();
    void programmaticFillAnchorsAfterQsySettles();
    void callPresentAtStartupAnchorsAtFirstPoll();
    void loggedCallIsForgotten();
    void narrowModeRestoresOnlyCloseBy();
    void edgesMatchOnBothSides();
    void nearestParkedCallWins();
    void nearestIgnoresCallsOutOfTheirOwnRange();
    void reparkingReplacesOldEntry();
    void clearingTheCallStopsTracking();
    void callsignShapeForBandMap();

private:
    using A = TuneAwayTracker::Action;
};

void TestTuneAway::typedCallWipesBeyond3kHz()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    QCOMPARE(t.onFrequency(14025.0, "K1ABC"), A::None);
    QCOMPARE(t.onFrequency(14028.0, "K1ABC"), A::None);   // exactly 3 kHz: keep
    QCOMPARE(t.onFrequency(14028.1, "K1ABC"), A::Wipe);
    QCOMPARE(t.park("K1ABC", {{"SNr", "12"}}), 14025.0); // parked where typed
    QCOMPARE(t.parked().size(), 1);
}

void TestTuneAway::narrowModeWipesBeyond1kHz()
{
    const TuneAwayLimits narrow{1.0, 0.3};
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 7025.0);
    QCOMPARE(t.onFrequency(7025.4, "K1ABC", narrow), A::None);   // zero-beating
    QCOMPARE(t.onFrequency(7024.0, "K1ABC", narrow), A::None);   // exactly 1 kHz: keep
    QCOMPARE(t.onFrequency(7026.1, "K1ABC", narrow), A::Wipe);
}

void TestTuneAway::smallRetuneKeepsCall()
{
    TuneAwayTracker t;
    t.callChanged("W9XYZ", true, 7200.0);
    QCOMPARE(t.onFrequency(7201.5, "W9XYZ"), A::None);   // zero-beating
    QCOMPARE(t.onFrequency(7198.0, "W9XYZ"), A::None);
    QCOMPARE(t.onFrequency(7200.2, "W9XYZ"), A::None);
}

void TestTuneAway::tuneBackRestoresEntry()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    QCOMPARE(t.onFrequency(14040.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {{"SNr", "12"}, {"EXCHr", "CT"}});
    t.callChanged("", false, 14040.0);                    // entry cleared
    QCOMPARE(t.onFrequency(14040.0, ""), A::None);
    QCOMPARE(t.onFrequency(14026.2, ""), A::None);        // 1.2 kHz off: not yet
    QCOMPARE(t.onFrequency(14025.4, ""), A::Restore);
    QCOMPARE(t.restored().call, QStringLiteral("K1ABC"));
    QCOMPARE(t.restored().fields.value("EXCHr"), QStringLiteral("CT"));
    QVERIFY(t.parked().isEmpty());
    // The restored text arriving in the field changes nothing, and the
    // entry is anchored at its own frequency again.
    t.callChanged("K1ABC", false, 14025.4);
    QCOMPARE(t.anchorKhz(), 14025.0);
    QCOMPARE(t.onFrequency(14025.4, "K1ABC"), A::None);
    QCOMPARE(t.onFrequency(14030.0, "K1ABC"), A::Wipe);
}

void TestTuneAway::restoreNeedsEmptyCallField()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    QCOMPARE(t.onFrequency(14040.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {});
    t.callChanged("N9OH", true, 14040.0);                 // working someone else
    QCOMPARE(t.onFrequency(14025.0, "N9OH"), A::Wipe);    // tuned off N9OH...
    QCOMPARE(t.parked().size(), 1);                       // ...but no restore over it
}

// The call field upper-cases itself with a second setText(), which arrives as
// a non-typed change. It must not be mistaken for a band map fill.
void TestTuneAway::upperCasePassIsNotAProgrammaticFill()
{
    TuneAwayTracker t;
    t.callChanged("k1a", true, 21030.0);
    t.callChanged("K1A", false, 21030.0);
    QCOMPARE(t.anchorKhz(), 21030.0);
    QCOMPARE(t.onFrequency(21034.0, "K1A"), A::Wipe);
}

// A band map click fills the call and then the rig QSYs there. Polls during
// the move must not anchor (or wipe) the new call.
void TestTuneAway::programmaticFillAnchorsAfterQsySettles()
{
    TuneAwayTracker t;
    t.callChanged("DL1ABC", false, 14005.0);
    QCOMPARE(t.onFrequency(14005.0, "DL1ABC"), A::None);  // old frequency
    QCOMPARE(t.onFrequency(14018.0, "DL1ABC"), A::None);  // moving
    QCOMPARE(t.anchorKhz(), 0.0);
    QCOMPARE(t.onFrequency(14022.1, "DL1ABC"), A::None);  // arriving
    QCOMPARE(t.onFrequency(14022.1, "DL1ABC"), A::None);  // settled
    QCOMPARE(t.anchorKhz(), 14022.1);
    QCOMPARE(t.onFrequency(14030.0, "DL1ABC"), A::Wipe);
}

void TestTuneAway::callPresentAtStartupAnchorsAtFirstPoll()
{
    TuneAwayTracker t;
    QCOMPARE(t.onFrequency(3550.0, "VE3XYZ"), A::None);
    QCOMPARE(t.anchorKhz(), 3550.0);
    QCOMPARE(t.onFrequency(3560.0, "VE3XYZ"), A::Wipe);
}

void TestTuneAway::loggedCallIsForgotten()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    QCOMPARE(t.onFrequency(14040.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {});
    t.forget("k1abc");
    t.callChanged("", false, 14040.0);
    QCOMPARE(t.onFrequency(14025.0, ""), A::None);
}

// CW: another station 500 Hz away is a different QSO.
void TestTuneAway::narrowModeRestoresOnlyCloseBy()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 7025.0);
    QCOMPARE(t.onFrequency(7040.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {}, TuneAwayLimits{1.0, 0.3});
    t.callChanged("", false, 7040.0);
    QCOMPARE(t.onFrequency(7025.5, ""), A::None);
    QCOMPARE(t.onFrequency(7024.6, ""), A::None);
    QCOMPARE(t.onFrequency(7025.2, ""), A::Restore);
    QCOMPARE(t.restored().call, QStringLiteral("K1ABC"));
}

// Exactly at the limit counts as still on the call, above and below it, on
// any frequency a 10 Hz dial can show (floating point must not decide).
void TestTuneAway::edgesMatchOnBothSides()
{
    const TuneAwayLimits cw{1.0, 0.3};
    for (int hz = 10100000; hz <= 10150000; hz += 10) {
        for (int side : {-1, 1}) {
            TuneAwayTracker t;
            t.callChanged("K1ABC", true, hz / 1000.0);
            QCOMPARE(t.onFrequency((hz + side * 1000) / 1000.0, "K1ABC", cw), A::None);
            QCOMPARE(t.onFrequency((hz + side * 1010) / 1000.0, "K1ABC", cw), A::Wipe);
            t.park("K1ABC", {}, cw);
            t.callChanged("", false, 0.0);
            QCOMPARE(t.onFrequency((hz + side * 310) / 1000.0, ""), A::None);
            QCOMPARE(t.onFrequency((hz + side * 300) / 1000.0, ""), A::Restore);
        }
    }
}

void TestTuneAway::nearestParkedCallWins()
{
    TuneAwayTracker t;
    t.callChanged("AA1A", true, 7030.0);
    QCOMPARE(t.onFrequency(7040.0, "AA1A"), A::Wipe);
    t.park("AA1A", {});
    t.callChanged("BB2B", true, 7030.8);
    QCOMPARE(t.onFrequency(7040.0, "BB2B"), A::Wipe);
    t.park("BB2B", {});
    t.callChanged("", false, 7040.0);
    QCOMPARE(t.onFrequency(7030.6, ""), A::Restore);
    QCOMPARE(t.restored().call, QStringLiteral("BB2B"));
}

// The closest call is a CW one just out of its range: the phone call that is
// in range comes back instead.
void TestTuneAway::nearestIgnoresCallsOutOfTheirOwnRange()
{
    TuneAwayTracker t;
    t.callChanged("AA1A", true, 7125.0);
    QCOMPARE(t.onFrequency(7140.0, "AA1A"), A::Wipe);
    t.park("AA1A", {});
    t.callChanged("BB2B", true, 7126.4);
    QCOMPARE(t.onFrequency(7140.0, "BB2B"), A::Wipe);
    t.park("BB2B", {}, TuneAwayLimits{1.0, 0.3});
    t.callChanged("", false, 7140.0);
    QCOMPARE(t.onFrequency(7125.9, ""), A::Restore);      // BB2B 0.5 off, AA1A 0.9
    QCOMPARE(t.restored().call, QStringLiteral("AA1A"));
}

void TestTuneAway::reparkingReplacesOldEntry()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    QCOMPARE(t.onFrequency(14040.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {});
    t.callChanged("K1ABC", true, 14200.0);                // heard him again up the band
    QCOMPARE(t.onFrequency(14210.0, "K1ABC"), A::Wipe);
    t.park("K1ABC", {});
    QCOMPARE(t.parked().size(), 1);
    QCOMPARE(t.parked().first().freqKhz, 14200.0);
}

void TestTuneAway::clearingTheCallStopsTracking()
{
    TuneAwayTracker t;
    t.callChanged("K1ABC", true, 14025.0);
    t.callChanged("", true, 14025.0);                     // operator cleared it
    QCOMPARE(t.onFrequency(14040.0, ""), A::None);
    QVERIFY(t.parked().isEmpty());
}

void TestTuneAway::callsignShapeForBandMap()
{
    QVERIFY(TuneAwayTracker::looksLikeCallsign("K1A"));
    QVERIFY(TuneAwayTracker::looksLikeCallsign("pj2/n9oh"));
    QVERIFY(TuneAwayTracker::looksLikeCallsign("YB1AR/2"));
    QVERIFY(!TuneAwayTracker::looksLikeCallsign("K1"));
    QVERIFY(!TuneAwayTracker::looksLikeCallsign("KKK"));
    QVERIFY(!TuneAwayTracker::looksLikeCallsign("599"));
    QVERIFY(!TuneAwayTracker::looksLikeCallsign("K1A?"));
}

QTEST_MAIN(TestTuneAway)
#include "test_tuneaway.moc"
