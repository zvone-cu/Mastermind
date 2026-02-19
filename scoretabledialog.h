#ifndef SCORETABLEDIALOG_H
#define SCORETABLEDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QVector>
#include <QVariant>
#include <QLabel>
#include <optional>
#include "scoreentry.h"

class ScoreTableDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ScoreTableDialog(QWidget *parent = nullptr);
    ~ScoreTableDialog();

    void loadScores(int currentEntropy, const std::optional<ScoreEntry>& highlightEntry = std::nullopt);

signals:
    void gameRecordSelected(QString secretCode, QString chosenColors, QString evaluationResults);

private slots:
    void onScoreCellClicked(int row, int column);

private:
    QTableWidget *scoreTable;
    QLabel *entropyLabel;
    QVector<ScoreEntry> scoreEntries; // Store all loaded scores

    // Helper function to parse a CSV line
    ScoreEntry parseScoreEntry(const QString &line);
};

#endif // SCORETABLEDIALOG_H
