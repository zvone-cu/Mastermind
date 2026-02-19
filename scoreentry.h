#ifndef SCOREENTRY_H
#define SCOREENTRY_H

#include <QString>
#include <QVector>
#include <QStringList>
#include <QRegularExpression>

// Structure to hold a single score entry from the CSV
struct ScoreEntry {
    QString playerName;
    int entropy = 0;
    int numberOfSteps = 0;
    int durationSeconds = 0;
    QString dateTime;
    QString secretCombination;
    QString chosenColors;
    QString evaluationResults;

    // Equality operator
    bool operator==(const ScoreEntry& other) const {
        return playerName == other.playerName &&
               entropy == other.entropy &&
               numberOfSteps == other.numberOfSteps &&
               durationSeconds == other.durationSeconds &&
               dateTime == other.dateTime;
    }

    // Helper to parse a single CSV line into a ScoreEntry struct
    static ScoreEntry parseScoreEntry(const QString &line) {
        ScoreEntry entry;
        QStringList parts;
        QString currentPart;
        bool inQuote = false;

        for (int i = 0; i < line.length(); ++i) {
            QChar c = line.at(i);
            if (c == '"') {
                inQuote = !inQuote;
            } else if (c == ',' && !inQuote) {
                parts << currentPart.trimmed(); // Trim any whitespace around the part
                currentPart.clear();
            } else {
                currentPart.append(c);
            }
        }
        parts << currentPart.trimmed(); // Add the last part

        // Remove quotes from parts
        for (int i = 0; i < parts.size(); ++i) {
            if (parts[i].startsWith('"') && parts[i].endsWith('"')) {
                parts[i] = parts[i].mid(1, parts[i].length() - 2);
            }
        }

        if (parts.size() >= 8) { // Expecting 8 columns in CSV as per saveResultsToCsv()
            entry.playerName = parts[0];
            entry.entropy = parts[1].toInt();
            entry.numberOfSteps = parts[2].toInt();
            entry.durationSeconds = parts[3].toInt();
            entry.dateTime = parts[4];
            entry.secretCombination = parts[5];
            entry.chosenColors = parts[6];
            entry.evaluationResults = parts[7];
        }
        return entry;
    }

    // Helper to convert a ScoreEntry back to a CSV line
    QString toCsvLine() const {
        QStringList fields;
        fields << QString("\"%1\"").arg(playerName);
        fields << QString::number(entropy);
        fields << QString::number(numberOfSteps);
        fields << QString::number(durationSeconds);
        fields << QString("\"%1\"").arg(dateTime);
        fields << QString("\"%1\"").arg(secretCombination);
        fields << QString("\"%1\"").arg(chosenColors);
        fields << QString("\"%1\"").arg(evaluationResults);
        return fields.join(",");
    }
};

#endif // SCOREENTRY_H
