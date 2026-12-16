/*
 * ContestLogX - Amateur Radio Contest Logging Software
 * Copyright (c) 2025-2026 Steve Woodruff, N9OH
 *
 * Released under the MIT License. See LICENSE file for details.
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QRegularExpression>
#include <QSet>

#include "utils/contestDefUtils.h"

// ContestDefUtils::sendsSerialNumber decides whether the status bar and the
// Next S/N panel show a next serial number. Run it against the shipped
// contest definitions so a new contest (or a definition edit) that changes
// the answer is noticed.
class TestContestDefUtils : public QObject
{
    Q_OBJECT

private slots:
    void serialContestsWithDefaultSetup();
    void dxOnlySerialDependsOnStationType();
    void stationClassSerials();
    void entryFieldLabelsSweepstakes();
    void entryFieldLabelsFallback();
    void noEntryLabelShowsInternalSuffix();

private:
    static QJsonObject load(const QString& name);
    static bool sends(const QJsonObject& def, const QString& stationClass = QString(),
                      const QMap<QString, QString>& prompts = {});
};

QJsonObject TestContestDefUtils::load(const QString& name)
{
    QFile f(QStringLiteral(CLX_SOURCE_DIR "/contests/") + name + ".json");
    if (!f.open(QIODevice::ReadOnly))
        return QJsonObject();
    return QJsonDocument::fromJson(f.readAll()).object();
}

bool TestContestDefUtils::sends(const QJsonObject& def, const QString& stationClass,
                                const QMap<QString, QString>& prompts)
{
    return ContestDefUtils::sendsSerialNumber(def, stationClass,
        [&prompts](const QString& id) { return prompts.value(id); });
}

// With no station class and no setup answers, exactly these definitions send
// a serial number. Update this list when a contest with a serial is added.
// (OK-OM, RDXC and SP DX send one only from DX stations - see below.)
void TestContestDefUtils::serialContestsWithDefaultSetup()
{
    const QStringList expected = {
        "arrl_ss", "cqp", "cqwpx", "nasprint_ssb", "ocdx", "paqp", "rsgb_iota", "vaqp"
    };

    QDir dir(QStringLiteral(CLX_SOURCE_DIR "/contests"));
    const QStringList files = dir.entryList({"*.json"}, QDir::Files, QDir::Name);
    QVERIFY(files.size() > 50);

    QStringList actual;
    for (const QString& file : files) {
        const QString name = QFileInfo(file).completeBaseName();
        const QJsonObject def = load(name);
        QVERIFY2(!def.isEmpty(), qPrintable("cannot parse " + file));
        if (sends(def))
            actual << name;
    }
    QCOMPARE(actual, expected);
}

// OK-OM, RDXC and SP DX: DX stations send a serial; home stations send their
// county / oblast / province instead.
void TestContestDefUtils::dxOnlySerialDependsOnStationType()
{
    const QMap<QString, QString> home = {{"okomdx", "OK_OM"}, {"rdxc", "UA"}, {"spdx", "SP"}};
    for (auto it = home.cbegin(); it != home.cend(); ++it) {
        const QJsonObject def = load(it.key());
        QVERIFY2(!def.isEmpty(), qPrintable(it.key()));
        QVERIFY2(sends(def, QString(), {{"stationType", "DX"}}), qPrintable(it.key() + " DX"));
        QVERIFY2(!sends(def, QString(), {{"stationType", it.value()}}), qPrintable(it.key() + " home"));
    }
}

// ARRL 10m: only the DX class sends a serial. YBDX: its serial classes do.
void TestContestDefUtils::stationClassSerials()
{
    const QJsonObject arrl10 = load("arrl_10m");
    QVERIFY(!arrl10.isEmpty());
    QVERIFY(sends(arrl10, "DX"));
    QVERIFY(!sends(arrl10, "W_VE_XE"));

    const QJsonObject ybdx = load("ybdx");
    QVERIFY(!ybdx.isEmpty());
    QVERIFY(sends(ybdx, "SO_ANY_POWER"));

    const QJsonObject naqp = load("naqp");
    QVERIFY(!naqp.isEmpty());
    QVERIFY(!sends(naqp, "SO_UNASSISTED_CW"));
}

// The entry panel used to label boxes with the raw log column ("SNr:",
// "PRECr:"); a podcast reviewer called out the "trailing r's".
void TestContestDefUtils::entryFieldLabelsSweepstakes()
{
    const QJsonObject ss = load(QStringLiteral("arrl_ss"));
    QVERIFY(!ss.isEmpty());
    QCOMPARE(ContestDefUtils::entryFieldLabel(ss, QStringLiteral("SNr")),   QStringLiteral("Nr"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(ss, QStringLiteral("PRECr")), QStringLiteral("Prec"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(ss, QStringLiteral("CHKr")),  QStringLiteral("Chk"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(ss, QStringLiteral("EXCHr")), QStringLiteral("Sec"));
}

// Contests whose qsoFields don't name an entry column fall back to the column
// without its suffix; a sent column says so (General DXCC has RSTs and RSTr).
void TestContestDefUtils::entryFieldLabelsFallback()
{
    const QJsonObject none;
    QCOMPARE(ContestDefUtils::entryFieldLabel(none, QStringLiteral("RSTr")),  QStringLiteral("RST"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(none, QStringLiteral("RSTs")),  QStringLiteral("RST Sent"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(none, QStringLiteral("EXCHr")), QStringLiteral("Exch"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(none, QStringLiteral("NAMEr")), QStringLiteral("Name"));
    QCOMPARE(ContestDefUtils::entryFieldLabel(none, QStringLiteral("NOTES")), QStringLiteral("NOTES"));

    const QJsonObject dxcc = load(QStringLiteral("general_dxcc"));
    QVERIFY(!dxcc.isEmpty());
    QVERIFY(ContestDefUtils::entryFieldLabel(dxcc, QStringLiteral("RSTs"))
            != ContestDefUtils::entryFieldLabel(dxcc, QStringLiteral("RSTr")));
}

// Across every shipped contest: no entry label ends in the internal lowercase
// s/r suffix, none is empty, and no panel shows the same label twice.
void TestContestDefUtils::noEntryLabelShowsInternalSuffix()
{
    QDir dir(QStringLiteral(CLX_SOURCE_DIR "/contests"));
    const QStringList files = dir.entryList({QStringLiteral("*.json")}, QDir::Files);
    QVERIFY(!files.isEmpty());
    for (const QString& file : files) {
        const QJsonObject def = load(file.chopped(5));
        const QJsonArray entry = def.value(QStringLiteral("ui")).toObject()
                                    .value(QStringLiteral("entryFields")).toArray();
        QSet<QString> seen;
        for (const QJsonValue& v : entry) {
            const QString col = v.toString();
            if (col == QLatin1String("CALL")) continue;
            const QString label = ContestDefUtils::entryFieldLabel(def, col);
            const QString where = file + ": " + col + " -> '" + label + "'";
            QVERIFY2(!label.isEmpty(), qPrintable(where));
            // A raw column name ("SNr", "RSTr") must never be the label;
            // "Nr" is fine (one capital), "SNr" is not.
            static const QRegularExpression rawColumn(QStringLiteral("^[A-Z]{2,}[rs]$"));
            QVERIFY2(!rawColumn.match(label).hasMatch(), qPrintable(where));
            QVERIFY2(label != col || !rawColumn.match(col).hasMatch(), qPrintable(where));
            QVERIFY2(!seen.contains(label), qPrintable(where + " (duplicate)"));
            seen.insert(label);
        }
    }
}

QTEST_MAIN(TestContestDefUtils)
#include "test_contestdefutils.moc"
