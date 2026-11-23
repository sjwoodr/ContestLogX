/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include "../src/utils/exportFormat.h"

class TestExportFormat : public QObject
{
    Q_OBJECT

private slots:
    void testDialogListsCabrillo();
    void testFilterPicksFormatAndExtension();
    void testKnownExtensionWins();
    void testUnknownFilterKeepsAdifDefault();
};

namespace {

// The dialog's filters, in order, as the save dialog reports the chosen one.
QStringList filters()
{
    return ExportFormats::dialogFilters().split(";;");
}

} // namespace

// The reported problem: File > Export offered only ADIF and CSV, so an
// operator never found Cabrillo and sent ADIF to the ARRL, which rejected it.
void TestExportFormat::testDialogListsCabrillo()
{
    const QStringList list = filters();
    QCOMPARE(list.size(), 3);
    QVERIFY(list[0].startsWith("ADIF"));  // still the default
    QVERIFY(list[1].startsWith("CSV"));
    QVERIFY(list[2].startsWith("Cabrillo"));
    QVERIFY(list[2].contains("*.log"));
}

void TestExportFormat::testFilterPicksFormatAndExtension()
{
    const QStringList list = filters();

    ExportChoice c = ExportFormats::resolve("/home/op/w1aw-ss", list[2]);
    QCOMPARE(c.format, ExportFormat::Cabrillo);
    QCOMPARE(c.fileName, QString("/home/op/w1aw-ss.log"));

    c = ExportFormats::resolve("/home/op/w1aw-ss", list[1]);
    QCOMPARE(c.format, ExportFormat::Csv);
    QCOMPARE(c.fileName, QString("/home/op/w1aw-ss.csv"));

    c = ExportFormats::resolve("/home/op/w1aw-ss", list[0]);
    QCOMPARE(c.format, ExportFormat::Adif);
    QCOMPARE(c.fileName, QString("/home/op/w1aw-ss.adi"));
}

// A typed extension is what the operator meant, whatever filter is showing.
void TestExportFormat::testKnownExtensionWins()
{
    const QStringList list = filters();

    for (const QString name : {QString("ss.log"), QString("ss.LOG"), QString("ss.cbr"), QString("ss.cab")}) {
        const ExportChoice c = ExportFormats::resolve(name, list[0]);
        QCOMPARE(c.format, ExportFormat::Cabrillo);
        QCOMPARE(c.fileName, name);
    }

    ExportChoice c = ExportFormats::resolve("ss.adi", list[2]);
    QCOMPARE(c.format, ExportFormat::Adif);
    QCOMPARE(c.fileName, QString("ss.adi"));

    c = ExportFormats::resolve("ss.adif", list[2]);
    QCOMPARE(c.format, ExportFormat::Adif);
    QCOMPARE(c.fileName, QString("ss.adif"));

    c = ExportFormats::resolve("ss.csv", list[2]);
    QCOMPARE(c.format, ExportFormat::Csv);
    QCOMPARE(c.fileName, QString("ss.csv"));
}

void TestExportFormat::testUnknownFilterKeepsAdifDefault()
{
    const ExportChoice c = ExportFormats::resolve("ss", QString());
    QCOMPARE(c.format, ExportFormat::Adif);
    QCOMPARE(c.fileName, QString("ss.adi"));
}

QTEST_MAIN(TestExportFormat)
#include "test_exportformat.moc"
