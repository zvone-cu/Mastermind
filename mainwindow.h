#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QIcon>
#include <QSize>
#include <QMap>
#include <QVector>
#include "configurationdialog.h"
#include "scoreentry.h"

#include <QElapsedTimer>

#include <optional>

class PlayerTableDialog; // Forward declaration

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
class QPushButton;
class QLabel;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Re-draws the entire game board, resetting the state for a new game.
    void drawBoard(int entropy);
    // Sets which row is currently active for guessing.
    void setActiveRow(int row);

    // The popup widget used for color selection.
    QWidget *popup;

public slots:
    // Reconstructs and displays a read-only view of a past game from a score record.
    void reconstructBoardFromRecord(QString secretCode, QString chosenColors, QString evaluationResults);


private slots:
    // Handlers for menu actions, automatically connected by Qt's meta-object system.
    void on_actionConfiguration_triggered();
    void on_actionQuit_triggered();
    void on_actionNew_game_triggered();
    void on_actionQuit_current_game_triggered();
    void on_actionGame_rules_triggered();
    void on_actionAbout_triggered();
    void on_actionScore_table_triggered();
    void on_actionPlayer_table_triggered(); // New slot for player table

private:
    Ui::MainWindow *ui;

    // --- Game State Variables ---
    QPushButton *activeSlotButton = nullptr;    // Pointer to the guess button currently being modified.
    QMap<int, QPushButton*> slotButtons;        // Maps a unique ID to each guess button on the board.
    QVector<QVector<QLabel*>> feedbackLabels;   // 2D vector storing pointers to the feedback peg labels.
    QVector<QVector<QString>> chosenColors;     // 2D vector storing the color names chosen by the player.
    QVector<QVector<QString>> evaluationResults; // 2D vector storing the evaluation results ("black", "white").
    QVector<QPushButton*> rowButtons;           // Stores pointers to the "OK" buttons for each row.
    QVector<QString> secretCode;                // The secret combination the player is trying to guess.
    QList<QString> availableColors;             // The subset of colors available for the current game based on entropy.
    QList<QString> allColors;                   // The master list of all possible colors in the game.
    int activeRow;                              // The current row (1-indexed) that the player can interact with.
    int totalRows;                              // The total number of rows (guesses) for the current game.
    int m_entropy;                              // The number of available colors, determines game difficulty.
    QString m_playerName;                       // The name of the current player.
    QColor m_boardBackgroundColor;              // The background color of the wooden board.
    QElapsedTimer gameStartTime;                        // Timer to track the duration of the game.
    bool m_gameOver;                            // Flag to indicate if the game has ended.
    const QColor DarkBrownBorderColor = QColor("#5C3317"); // Defines the standard color for most borders.

    // --- Private Methods ---
    bool eventFilter(QObject *watched, QEvent *event) override;
    void onPinRightClicked(int buttonId);
    // Slot for handling clicks on the main guess buttons.
    void onPushButton(int n);
    // Slot for handling clicks on the color selection popup buttons.
    void onPushPopupButton(int n);
    // Slot for handling clicks on the "OK" button to confirm a row's guess.
    void onRowLabelClicked(int row);

    // --- Drawing Helper Methods ---
    // Creates a pixmap for an empty guess slot.
    QPixmap createEmptySlotPixmap(const QColor &fillColor);
    // Creates a pixmap for a slot containing a colored peg.
    QPixmap createColoredPegPixmap(const QColor &pegColor);
    // Creates a pixmap for the "no color" selection button.
    QPixmap createNoColorPixmap();

    // --- UI Management ---
    // Clears the secret code display area at the top.
    void clearSecretCodeFrame();
    // Draws the secret code in the top frame when the game is over.
    void displaySecretCodeInFrame();
    // Manages saving game results to the CSV file.
    std::optional<ScoreEntry> saveResultsToCsv();

    // Manages saving player total results to the CSV file.
    QPair<int, int> updatePlayerTotalResults(const QString& playerName, bool solved);

};
#endif // MAINWINDOW_H
