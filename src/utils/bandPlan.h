/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#ifndef BANDPLAN_H
#define BANDPLAN_H

#include <QString>

class BandPlan
{
public:
    static QString freq2Mode(double freqMHz);
    static QString freq2Band(double freqKhz);
    // Edges of a band named as freq2Band() names it ("20m"); false if unknown.
    static bool bandEdgesKhz(const QString &band, double &startKhz, double &endKhz);
    static QString freq2CabrilloBand(double freqKhz);

    // Where a "go to band" button should land, by the kind of mode the rig
    // is in: a usual operating frequency (40m: phone 7200, CW 7030, digital
    // 7074 kHz), not the band edge. 0 if the band is unknown.
    enum class ModeClass { Phone, Cw, Digital };
    static double landingFreqKhz(const QString &band, ModeClass modeClass);

    // Conventional SSB sideband for a frequency: LSB below 10 MHz, USB
    // above, and USB on 60m (channelized, USB by regulation).
    static QString ssbSideband(double freqKhz);
};

#endif // BANDPLAN_H
