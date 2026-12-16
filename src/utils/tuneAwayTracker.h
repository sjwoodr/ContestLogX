/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#ifndef TUNEAWAYTRACKER_H
#define TUNEAWAYTRACKER_H

#include <QList>
#include <QMap>
#include <QString>

// How far counts as tuned away, and how close as back again. Set per kind of
// mode in Preferences (Settings::getTuneAwayLimits): CW and digital stations
// sit close together in a contest, so they default to shorter distances than
// phone. The defaults here are the phone ones.
struct TuneAwayLimits {
    double clearKhz = 3.0;     // further than this from the call wipes it
    double restoreKhz = 1.0;   // within this of a parked call restores it
};

// "Tune away wipes the call" (N1MM: "QSYing wipes the call & spots QSO in
// bandmap"). An unlogged call in the entry window belongs to the frequency
// where it was entered. Tune more than a few kHz away and the entry is
// parked - the caller clears the entry window and drops the call on the band
// map. Tune back to a parked frequency with an empty call field and the
// entry comes back.
//
// One tracker per radio. Pure logic, no widgets: MainWindow feeds it call
// edits and rig frequency polls and acts on what it returns.
class TuneAwayTracker
{
public:
    struct Parked {
        QString call;
        double freqKhz = 0.0;
        QMap<QString, QString> fields;   // exchange column -> text
        double restoreKhz = 0.0;         // how close counts as back on it
    };

    enum class Action { None, Wipe, Restore };

    // A programmatic fill (spot click, decoder click) is anchored once two
    // polls agree within this, so a QSY still in progress doesn't count.
    static constexpr double kSettleKhz = 0.5;
    // 1 Hz of slack when comparing distances: 10137.1 - 10136.8 comes out a
    // hair over 0.3 in floating point, and both edges should behave alike.
    static constexpr double kSlackKhz = 0.001;
    static constexpr int kMaxParked = 50;

    // The call field changed. typedByOperator: from a keystroke (anchor at
    // the current frequency). Otherwise it was filled in by CLX - a band map
    // or decoder click, a WSJT-X prefill, a restore - and the rig may still
    // be moving there, so anchor once the frequency settles. Comparison is
    // case-insensitive (the field upper-cases itself with a second setText).
    void callChanged(const QString& call, bool typedByOperator, double currentKhz);

    // A rig frequency poll. Wipe: park the entry the caller reports via
    // park() and clear the entry window. Restore: fill the entry window from
    // restored(). Call with the call field's current text and the
    // limits for the rig's mode.
    Action onFrequency(double freqKhz, const QString& currentCall,
                       const TuneAwayLimits& limits = TuneAwayLimits());

    // After Wipe: store the entry (call and exchange fields) at its anchor.
    // The limits are those of the mode it was heard in, and stay with it if
    // the mode changes later. Returns the frequency it was parked at, for the
    // band map spot.
    double park(const QString& call, const QMap<QString, QString>& fields,
                const TuneAwayLimits& limits = TuneAwayLimits());

    // After Restore: the entry to put back.
    const Parked& restored() const { return m_restored; }

    // A call was logged: never bring it back.
    void forget(const QString& call);

    // Worth a band map spot: letters and a digit, 3+ characters ("K1A",
    // "PJ2/N9OH"). A half-typed "K1" is still wiped, just not spotted.
    static bool looksLikeCallsign(const QString& call);

    const QList<Parked>& parked() const { return m_parked; }
    double anchorKhz() const { return m_anchorKhz; }

private:
    QString m_call;            // upper-cased call last seen in the field
    double m_anchorKhz = 0.0;  // where m_call belongs; 0 = not anchored yet
    bool m_pendingAnchor = false;
    double m_lastPollKhz = 0.0;
    QList<Parked> m_parked;
    Parked m_restored;
};

#endif // TUNEAWAYTRACKER_H
