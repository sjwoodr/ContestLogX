/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include "exportFormat.h"

#include <QFileInfo>

namespace {

const QString ADIF_FILTER = QStringLiteral("ADIF Files (*.adi)");
const QString CSV_FILTER = QStringLiteral("CSV Files (*.csv)");
const QString CABRILLO_FILTER = QStringLiteral("Cabrillo - for contest submission (*.log *.cbr *.cab)");

} // namespace

QString ExportFormats::dialogFilters()
{
    return ADIF_FILTER + ";;" + CSV_FILTER + ";;" + CABRILLO_FILTER;
}

ExportChoice ExportFormats::resolve(const QString& fileName, const QString& selectedFilter)
{
    const QString ext = QFileInfo(fileName).suffix().toLower();
    if (ext == "adi" || ext == "adif")
        return {ExportFormat::Adif, fileName};
    if (ext == "csv")
        return {ExportFormat::Csv, fileName};
    if (ext == "log" || ext == "cbr" || ext == "cab")
        return {ExportFormat::Cabrillo, fileName};

    if (selectedFilter == CSV_FILTER)
        return {ExportFormat::Csv, fileName + ".csv"};
    if (selectedFilter == CABRILLO_FILTER)
        return {ExportFormat::Cabrillo, fileName + ".log"};
    return {ExportFormat::Adif, fileName + ".adi"};
}
