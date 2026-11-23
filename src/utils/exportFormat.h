/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#ifndef EXPORTFORMAT_H
#define EXPORTFORMAT_H

#include <QString>

// File > Export offers every export format in one save dialog. Cabrillo used
// to live only under Contest > Generate Cabrillo log, so operators who looked
// for it under Export found ADIF and CSV, uploaded ADIF to the sponsor and had
// it rejected. Listing it here sends them to the same Cabrillo writer.
enum class ExportFormat { Adif, Csv, Cabrillo };

struct ExportChoice
{
    ExportFormat format;
    QString fileName;  // with the format's extension added if it had none we know
};

class ExportFormats
{
public:
    // Filter list for the File > Export save dialog; ADIF first, so it stays
    // the default.
    static QString dialogFilters();

    // Which format to write: a known extension on the typed name wins,
    // otherwise the filter picked in the dialog decides and its extension is
    // added (ADIF if the filter is unknown, as before).
    static ExportChoice resolve(const QString& fileName, const QString& selectedFilter);
};

#endif // EXPORTFORMAT_H
