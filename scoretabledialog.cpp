#include "scoretabledialog.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>
#include "scoreentry.h" // Include the new header
#include "path_helper.h"

ScoreTableDialog::ScoreTableDialog(QWidget *parent) :
    QDialog(parent)
{
    setWindowTitle("Mastermind - Top 20");
    setMinimumSize(600, 600);

    // Initialize entropy label
    entropyLabel = new QLabel(this);
    entropyLabel->setAlignment(Qt::AlignCenter);
    entropyLabel->setStyleSheet("font-weight: bold; font-size: 16px; margin-bottom: 10px; color: white;"); // Style the label and force white text

    scoreTable = new QTableWidget(this);
    scoreTable->setStyleSheet("QTableWidget::item { color: white; }"); // Set text color to white
    scoreTable->setColumnCount(4); // Player Name, Number of Steps, Duration, Date and Time
    scoreTable->setHorizontalHeaderLabels({"Player Name", "Steps", "Duration (s)", "Date & Time"});
    scoreTable->horizontalHeader()->setStretchLastSection(true);
    scoreTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Make table read-only
    scoreTable->setSelectionBehavior(QAbstractItemView::SelectRows); // Select entire rows
    scoreTable->setSelectionMode(QAbstractItemView::SingleSelection); // Only allow single row selection

    // Connect the cellClicked signal to our new slot
    connect(scoreTable, &QTableWidget::cellClicked, this, &ScoreTableDialog::onScoreCellClicked);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(entropyLabel); // Add label above the table
    mainLayout->addWidget(scoreTable);
    setLayout(mainLayout);
}

ScoreTableDialog::~ScoreTableDialog()
{
    // Destructor for QDialog will automatically delete child widgets
}

void ScoreTableDialog::onScoreCellClicked(int row, int column)
{
    // Ensure the row index is valid
    if (row >= 0 && row < scoreEntries.size()) {
        const ScoreEntry& selectedEntry = scoreEntries[row];
        // Emit the signal with the data for reconstruction
        emit gameRecordSelected(selectedEntry.secretCombination, selectedEntry.chosenColors, selectedEntry.evaluationResults);
        // Accept the dialog to close it
        accept();
    }
}

void ScoreTableDialog::loadScores(int currentEntropy, const std::optional<ScoreEntry>& highlightEntry)
{
    // Update the entropy label
    entropyLabel->setText(QString("Entropy category: %1").arg(currentEntropy));

    QFile file(getResultsFilePath());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "<span style='color: white;'>Could not open mastermind_results.csv.</span>");
        return;
    }

    QTextStream in(&file);
    QString headerLine = in.readLine(); // Read and discard header

    QVector<ScoreEntry> allScores;
    while (!in.atEnd()) {
        QString line = in.readLine();
        ScoreEntry entry = ScoreEntry::parseScoreEntry(line);
        if (entry.entropy == currentEntropy) {
            allScores.append(entry);
        }
    }
    file.close();

    // Sort scores: first by numberOfSteps (ascending), then by durationSeconds (ascending)
    std::sort(allScores.begin(), allScores.end(), [](const ScoreEntry &a, const ScoreEntry &b) {
        if (a.numberOfSteps != b.numberOfSteps) {
            return a.numberOfSteps < b.numberOfSteps;
        }
        return a.durationSeconds < b.durationSeconds;
    });

    // Take top 20 scores for display
    scoreEntries.clear(); // Clear previous entries
    for (int i = 0; i < qMin(20, allScores.size()); ++i) {
        scoreEntries.append(allScores[i]);
    }

    // Populate the table
    scoreTable->setRowCount(scoreEntries.size());
    for (int i = 0; i < scoreEntries.size(); ++i) {
        // Set Player Name
        QTableWidgetItem *playerNameItem = new QTableWidgetItem(scoreEntries[i].playerName);
        playerNameItem->setToolTip("click to show the game");
        scoreTable->setItem(i, 0, playerNameItem);

        // Set Steps
        QTableWidgetItem *stepsItem = new QTableWidgetItem(QString::number(scoreEntries[i].numberOfSteps));
        stepsItem->setToolTip("click to show the game");
        scoreTable->setItem(i, 1, stepsItem);

        // Set Duration
        QTableWidgetItem *durationItem = new QTableWidgetItem(QString::number(scoreEntries[i].durationSeconds));
        durationItem->setToolTip("click to show the game");
        scoreTable->setItem(i, 2, durationItem);

        // Set Date & Time
        QTableWidgetItem *dateTimeItem = new QTableWidgetItem(scoreEntries[i].dateTime);
        dateTimeItem->setToolTip("click to show the game");
        scoreTable->setItem(i, 3, dateTimeItem);
    }

    if (highlightEntry) {
        for (int i = 0; i < scoreEntries.size(); ++i) {
            if (scoreEntries[i] == *highlightEntry) {
                scoreTable->selectRow(i);
                break;
            }
        }
    }
}
