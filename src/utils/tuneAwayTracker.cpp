/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include "tuneAwayTracker.h"

#include <QRegularExpression>
#include <QtGlobal>

void TuneAwayTracker::callChanged(const QString& call, bool typedByOperator, double currentKhz)
{
    const QString upper = call.trimmed().toUpper();
    if (upper.isEmpty()) {
        m_call.clear();
        m_anchorKhz = 0.0;
        m_pendingAnchor = false;
        return;
    }
    if (typedByOperator) {
        // The operator is entering this call where they're tuned now.
        m_call = upper;
        m_anchorKhz = currentKhz;
        m_pendingAnchor = false;
        return;
    }
    // Filled in by CLX. The same text again (the field's upper-case pass, or
    // our own restore) changes nothing.
    if (upper == m_call)
        return;
    m_call = upper;
    m_anchorKhz = 0.0;
    m_pendingAnchor = true;
    m_lastPollKhz = 0.0;
}

TuneAwayTracker::Action TuneAwayTracker::onFrequency(double freqKhz, const QString& currentCall,
                                                     const TuneAwayLimits& limits)
{
    if (freqKhz <= 0.0)
        return Action::None;
    const double previousPoll = m_lastPollKhz;
    m_lastPollKhz = freqKhz;

    if (currentCall.trimmed().isEmpty()) {
        m_call.clear();
        m_anchorKhz = 0.0;
        m_pendingAnchor = false;
        // Back on a parked call? Nearest one wins.
        int best = -1;
        double bestDist = 0.0;
        for (int i = 0; i < m_parked.size(); ++i) {
            const double d = qAbs(m_parked[i].freqKhz - freqKhz);
            if (d > m_parked[i].restoreKhz + kSlackKhz)
                continue;
            if (best < 0 || d <= bestDist) { best = i; bestDist = d; }
        }
        if (best < 0)
            return Action::None;
        m_restored = m_parked.takeAt(best);
        m_call = m_restored.call;
        m_anchorKhz = m_restored.freqKhz;
        return Action::Restore;
    }

    if (m_anchorKhz <= 0.0) {
        if (!m_pendingAnchor) {
            // A call we never saw entered (there at startup): it belongs here.
            m_call = currentCall.trimmed().toUpper();
            m_anchorKhz = freqKhz;
        } else if (previousPoll > 0.0 && qAbs(freqKhz - previousPoll) <= kSettleKhz) {
            m_anchorKhz = freqKhz;   // the rig has arrived
            m_pendingAnchor = false;
        }
        return Action::None;
    }

    if (qAbs(freqKhz - m_anchorKhz) > limits.clearKhz + kSlackKhz)
        return Action::Wipe;
    return Action::None;
}

double TuneAwayTracker::park(const QString& call, const QMap<QString, QString>& fields,
                             const TuneAwayLimits& limits)
{
    const double at = m_anchorKhz;
    const QString upper = call.trimmed().toUpper();
    // One parked entry per call: re-parking replaces the old one.
    forget(upper);
    m_parked.append({upper, at, fields, limits.restoreKhz});
    while (m_parked.size() > kMaxParked)
        m_parked.removeFirst();
    m_call.clear();
    m_anchorKhz = 0.0;
    m_pendingAnchor = false;
    return at;
}

void TuneAwayTracker::forget(const QString& call)
{
    const QString upper = call.trimmed().toUpper();
    for (int i = m_parked.size() - 1; i >= 0; --i) {
        if (m_parked[i].call == upper)
            m_parked.removeAt(i);
    }
}

bool TuneAwayTracker::looksLikeCallsign(const QString& call)
{
    static const QRegularExpression re(QStringLiteral("^(?=.*[A-Z])(?=.*[0-9])[A-Z0-9/]{3,}$"));
    return re.match(call.trimmed().toUpper()).hasMatch();
}
