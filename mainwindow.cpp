#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "configurationdialog.h"
#include "qpushbutton.h"
#include <QLabel>
#include <QPixmap>
#include <QPainter>
#include <QColor>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QDebug>
#include <QRandomGenerator>
#include <QApplication>
#include "scoretabledialog.h"
#include "playertabledialog.h"

#include <QBuffer>
#include <QImageWriter>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include "path_helper.h"


// Helper function to clear all widgets and items from a QLayout.
// This is used to reset the game board before drawing a new one.
void clearLayout(QLayout *layout) {
    if (!layout) return; // Do nothing if the layout is null.
    // Loop through all items in the layout.
    while (QLayoutItem *item = layout->takeAt(0)) {
        // If the item is a widget, delete it.
        if (QWidget *widget = item->widget()) {
            widget->deleteLater(); // Schedule the widget for deletion.
        }
        delete item; // Delete the layout item itself.
    }
}

// Constructor for the MainWindow class.
// This function initializes the main window, sets up the UI, prepares the game,
// and applies custom styling to the application.
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , activeRow(1) // Initialize activeRow to 1, representing the first playable row.
    , m_entropy(8) // Default entropy (number of rows/guesses).
    , m_playerName(qgetenv("USER").isEmpty() ? (qgetenv("USERNAME").isEmpty() ? "Nepoznat Netko" : QString(qgetenv("USERNAME"))) : QString(qgetenv("USER"))) // Get player name from environment variable or use a default.
    , m_boardBackgroundColor("#8B4513") // Define a standard background color for the game board elements.
{
    // Set up the user interface by loading it from the associated .ui file.

    ui->setupUi(this);

    //this->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);

    //this->setFixedSize(this->width(), this->height());
    //this->setFixedSize(this->width(),800);



    // Apply a dark background color to the entire main window to create a consistent theme.
    this->setStyleSheet("background-color: #3d2c1f;");

    // Dynamically style the frame that will later display the secret code.
    // This uses the predefined board background color for a consistent look.
    ui->secretCodeFrame->setStyleSheet(QString(
        "#secretCodeFrame {"
        "background-color: %1;"
        "border: 2px solid #5C3317;" // A darker brown for the border.
        "border-radius: 10px;"      // Rounded corners.
        "}"
    ).arg(m_boardBackgroundColor.name()));

    // Initialize the master list of all possible colors available in the game.
    // The actual colors used in a game will be a subset of this list, based on the entropy setting.
    allColors << "red" << "green" << "blue" << "yellow" << "purple" << "orange" << "darkCyan" << "gray" << "cyan" << "magenta";

    // Draw the initial game board with the default entropy.
    drawBoard(m_entropy);
    // Start the game timer as soon as the first game is set up.
    gameStartTime.start();

    // Apply a global stylesheet for tooltips and menus to ensure a consistent theme across the application.
    qApp->setStyleSheet(qApp->styleSheet() +
                        "QToolTip {"
                        "border: none;"
                        "color: white;"
                        "background-color: #5C3317;"
                        "font-size: 8pt;"
                        "}"
                        "QMenuBar {"
                        "background-color: transparent;"
                        "color: white;"
                        "}"
                        "QMenuBar::item:selected {"
                        "background-color: #8B4513;"
                        "}"
                        "QMenu {"
                        "background-color: #5C3317;"
                        "color: white;"
                        "border: 1px solid #8B4513;"
                        "}"
                        "QMenu::item {" // Explicitly set color for all menu items
                        "color: white;"
                        "}"
                        "QMenu::item:selected {"
                        "background-color: #8B4513;"
                        "}"
                        "QMessageBox, QDialog QPushButton, QMessageBox QPushButton {" // Force white text for QMessageBox and all dialog buttons
                        "color: white;"
                        "}"
                        "QTableWidget {" // Force white text for QTableWidget
                        "color: white;"
                        "}"
                        );


}

// Destructor for the MainWindow class.
// Cleans up the dynamically allocated UI object.
MainWindow::~MainWindow()
{
    delete ui; // Delete the UI object to free allocated memory.
}

// Sets the current active row for player interaction.
// @param row The 1-indexed row number to set as active.
void MainWindow::setActiveRow(int row)
{
    activeRow = row; // Update the active row.
    qDebug() << "Active row set to:" << activeRow; // Log the new active row.

    // Update the color of the row labels
    for (int i = 0; i < rowButtons.size(); ++i) {
        if (rowButtons[i]) {
            if (i + 1 == activeRow) {
                // Active row: dark brown text and visible with a dark brown border
                rowButtons[i]->setStyleSheet(
                    "color: #5C3317;" // Dark brown text
                    "font-weight: bold;"
                    "border: 1px solid #5C3317;" // Dark brown border
                    "border-radius: 5px;"         // Slightly rounded corners for the border
                    "background: transparent;"
                    "font-size: 18px;"
                );
                rowButtons[i]->setVisible(true);
                rowButtons[i]->setToolTip("Enter combination"); // Set tooltip for active row
            } else {
                // Inactive rows: black text, hidden, and no border
                rowButtons[i]->setStyleSheet(
                    "color: black;"
                    "font-weight: bold;"
                    "border: none;" // No border for inactive rows
                    "background: transparent;"
                    "font-size: 18px;"
                );
                rowButtons[i]->setVisible(false);
                rowButtons[i]->setToolTip(""); // Clear tooltip for inactive rows
            }
        }
    }
}


// Draws and initializes the game board. This function is called at the start of a new game
// or when game settings (like entropy) are changed. It's responsible for generating the UI
// for the guesses, feedback, and color selection palette.
// @param entropy The total number of rows (guesses) available for the current game.
void MainWindow::drawBoard(int entropy)
{
    m_gameOver = false; // Reset the game over flag for a new game.
    this->totalRows = entropy; // Store the total number of rows for this game.
    this->m_entropy = entropy; // Also store entropy in its dedicated member.

    // Determine the set of colors available for this game based on the entropy level.
    // A higher entropy means more colors are available.
    availableColors.clear();
    availableColors = allColors.mid(0, entropy);

    // --- SECRET CODE GENERATION ---
    // Randomly generate the secret code of 4 colors from the available color palette.
    secretCode.resize(4);
    for (int i = 0; i < 4; ++i) {
        int index = QRandomGenerator::global()->bounded(availableColors.size());
        secretCode[i] = availableColors[index];
    }
    qDebug() << "Secret code generated:" << secretCode; // Log the secret code for debugging purposes.

    // --- BOARD CLEARING AND RE-INITIALIZATION ---
    // Clear any existing widgets from the main grid layout to prepare for a new board.
    clearLayout(ui->gridLayout);
    // Clear all internal data structures that store the game state.
    slotButtons.clear();
    feedbackLabels.clear();
    chosenColors.clear();
    evaluationResults.clear();
    rowButtons.clear();
    activeRow = 1; // Reset the active row to the first one.


    // --- DATA STRUCTURE INITIALIZATION ---
    // Resize and initialize the 2D vectors that will hold the state of each row.
    chosenColors.resize(totalRows);
    for (int i = 0; i < totalRows; ++i) {
        chosenColors[i].resize(4);
        chosenColors[i].fill(""); // Player's chosen colors for each slot.
    }

    evaluationResults.resize(totalRows);
    for (int i = 0; i < totalRows; ++i) {
        evaluationResults[i].resize(4);
        evaluationResults[i].fill(""); // Feedback pegs (black/white) for each row.
    }

    feedbackLabels.resize(totalRows);
    for (int i = 0; i < totalRows; ++i) {
        feedbackLabels[i].resize(4); // Pointers to the UI labels for feedback pegs.
     }

    // Add a visual gap in the grid layout to separate the guess area from the feedback area.
    ui->gridLayout->setColumnMinimumWidth(5, 20);


    // --- DYNAMIC UI GENERATION FOR EACH ROW ---
    // Loop through the number of rows defined by entropy to build the game board UI.
    for (int i = 0; i < entropy; i++) {
        int row = i + 1; // Use 1-indexed row number for UI and logic.

        // Create the 'OK' button for each row, which is used to submit a guess.
        QPushButton* rowButton = new QPushButton("OK");
        rowButton->setStyleSheet("color: black; font-weight: bold; border: none; background: transparent; font-size: 18px;");
        ui->gridLayout->addWidget(rowButton, i, 0, Qt::AlignCenter);
        connect(rowButton, &QPushButton::clicked, [this, row]() { onRowLabelClicked(row); });
        rowButtons.append(rowButton);


        // --- GUESS SLOTS (LEFT SIDE) ---
        // Create a frame to group the 4 guess slots for styling.
        QFrame* guessCodeFrame = new QFrame();
        QHBoxLayout* guessCodeLayout = new QHBoxLayout(guessCodeFrame);
        guessCodeLayout->setContentsMargins(2, 2, 2, 2);
        guessCodeLayout->setSpacing(2);
        guessCodeFrame->setStyleSheet(
            "QFrame {"
            "border: 1px solid #5C3317;"
            "border-radius: 5px;"
            "background-color: transparent;"
            "}"
        );
        ui->gridLayout->addWidget(guessCodeFrame, i, 1, 1, 4);

        // Create the 4 push buttons for the player's color guesses.
        for (int j = 0; j < 4; j++) {
            QPushButton* b = new QPushButton();
            b->setIcon(QIcon(createEmptySlotPixmap(m_boardBackgroundColor))); // Initially empty.
            b->setIconSize(QSize(50, 50));
            b->setStyleSheet("border: none; padding: 0px;");
            b->setAutoFillBackground(true);
            guessCodeLayout->addWidget(b);

            int buttonId = i * 4 + j; // A unique ID for each button.
            slotButtons.insert(buttonId, b); // Store a pointer to the button.
            connect(b, &QPushButton::clicked, [this, buttonId]() { onPushButton(buttonId); });
            b->installEventFilter(this);
        }

        // --- FEEDBACK PEGS (RIGHT SIDE) ---
        // Create a frame to group the 4 feedback labels.
        QFrame* feedbackFrame = new QFrame();
        QHBoxLayout* feedbackLayout = new QHBoxLayout(feedbackFrame);
        feedbackLayout->setContentsMargins(2, 2, 2, 2);
        feedbackLayout->setSpacing(2);
        feedbackFrame->setStyleSheet(
            "QFrame {"
            "border: 1px solid #5C3317;"
            "border-radius: 5px;"
            "background-color: transparent;"
            "}"
        );
        ui->gridLayout->addWidget(feedbackFrame, i, 6, 1, 4);

        // Create the 4 labels to display the black and white feedback pegs.
        for (int k = 0; k < 4; k++) {
            QLabel* feedbackLabel = new QLabel();
            feedbackLabel->setStyleSheet("border: none; padding: 0px;");
            feedbackLabel->setPixmap(createEmptySlotPixmap(m_boardBackgroundColor)); // Initially empty.
            feedbackLayout->addWidget(feedbackLabel);
            feedbackLabels[i][k] = feedbackLabel; // Store a pointer to the label.
        }
    }
    // Apply a "wooden board" style to the main widget containing the grid layout.
    ui->gridLayout->parentWidget()->setStyleSheet(
        "background-color: #8B4513;"      // Brown background
        "border: 2px solid #5C3317;"      // Darker brown border
        "border-radius: 15px;"             // Rounded corners
    );


    // --- COLOR SELECTION POPUP ---
    // Create the popup window that will appear when a player clicks a guess slot.
    popup = new QWidget(this, Qt::Popup);
    QHBoxLayout *hLayout = new QHBoxLayout();

    // Create a button for each color available in the current game.
    for (int i = 0; i < availableColors.size(); i++) {
        QPushButton* b = new QPushButton();
        QString color = availableColors[i];
        b->setStyleSheet(QString(
            "background-color: %1;"
            "border-radius: 14px;"
            "min-width: 28px;"
            "max-width: 28px;"
            "min-height: 28px;"
            "max-height: 28px;"
        ).arg(color));
        hLayout->addWidget(b);
        int buttonId = i + 1;
        connect(b, &QPushButton::clicked, [this, buttonId]() { onPushPopupButton(buttonId); });
    }

    // Add a "No Color" button to the popup to allow players to clear a slot.
    QPushButton* noColorButton = new QPushButton();
    noColorButton->setIcon(QIcon(createNoColorPixmap()));
    noColorButton->setIconSize(QSize(28, 28));
    noColorButton->setStyleSheet("border: none; padding: 0px;");
    hLayout->addWidget(noColorButton);
    connect(noColorButton, &QPushButton::clicked, [this]() { onPushPopupButton(0); });
    popup->setLayout(hLayout);

    // Set the first row as the initially active one.
    setActiveRow(1);

    //this->setFixedSize(this->width(), this->height());

}

// Event filter to handle right-clicks on the main guess slot buttons for color reset.
bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::RightButton) {
            QPushButton *btn = qobject_cast<QPushButton*>(watched);
            if (btn && slotButtons.values().contains(btn)) {
                int buttonId = slotButtons.key(btn, -1);
                if (buttonId != -1) {
                    onPinRightClicked(buttonId);
                    return true;
                }
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

// Handles right-click on a pin in the active row to reset its color.
void MainWindow::onPinRightClicked(int buttonId)
{
    // Do not allow interaction if the game is over
    if (m_gameOver) {
        return;
    }

    // Calculate the 1-indexed row of the clicked button.
    int clickedRow = (buttonId / 4) + 1;

    // Only allow interaction if the clicked row is the active row.
    if (clickedRow != activeRow) {
        qDebug() << "Attempted to right-click button in row" << clickedRow << ", but active row is" << activeRow;
        return; // Do not reset if the row is not active.
    }

    QPushButton *btn = slotButtons.value(buttonId, nullptr);
    if (btn) {
        popup->hide();
        activeSlotButton = btn;
        onPushPopupButton(0); // Reset color (same as selecting "No Color" in popup)
    }
}

// Slot to handle clicks on the main guess slot buttons.
// @param n The unique ID of the clicked button.
void MainWindow::onPushButton(int n)
{
    // Do not allow interaction if the game is over
    if (m_gameOver) {
        return;
    }

    // Calculate the 1-indexed row of the clicked button.
    int clickedRow = (n / 4) + 1;

    // Only allow interaction if the clicked row is the active row.
    if (clickedRow != activeRow) {
        qDebug() << "Attempted to click button in row" << clickedRow << ", but active row is" << activeRow;
        return; // Do not show popup if the row is not active.
    }

    // Store which button was clicked and show the color selection popup.
    activeSlotButton = slotButtons.value(n, nullptr); // Get the QPushButton pointer using its ID.
    if (activeSlotButton) {
        // Get the global position of the activeSlotButton
        QPoint globalPos = activeSlotButton->mapToGlobal(QPoint(0, activeSlotButton->height()));
        popup->move(globalPos);

        popup->show(); // Display the popup for color selection.
        popup->raise(); // Bring the popup to the front.

    }
    qDebug()<< this << "clicked slot" << n; // Log the clicked slot.
}

// Slot to handle clicks on the color buttons within the popup.
// @param n The 1-indexed ID of the clicked color button.
void MainWindow::onPushPopupButton(int n)
{
    popup->hide(); // Hide the color selection popup.

    if (!activeSlotButton) {
        return; // Do nothing if no main slot button was active/waiting for a color.
    }

    // Find the unique ID, row, and column of the active slot button.
    int activeId = slotButtons.key(activeSlotButton, -1);
    if (activeId == -1) {
        return; // Should not happen if activeSlotButton was valid.
    }
    int row = activeId / 4; // 0-indexed row.
    int col = activeId % 4; // 0-indexed column.

    QString selectedColorName;
    QColor brushColor;

    if (n == 0) { // "No Color" option selected
        selectedColorName = ""; // Empty string for no color
        brushColor = m_boardBackgroundColor;
    } else {
        if (n < 1 || n > availableColors.size()) {
            return; // Invalid color index.
        }
        selectedColorName = availableColors[n - 1]; // Get the name of the selected color.
        brushColor = QColor(selectedColorName); // Convert color name string to QColor.
    }

    // Update the data structure (chosenColors) with the selected color for the current slot.
    chosenColors[row][col] = selectedColorName;
    qDebug() << "Updated chosenColors[" << row << "][" << col << "] to" << selectedColorName;
    qDebug() << "Current row colors:" << chosenColors[row];

    QIcon newIcon;
    if (n == 0) { // "No Color" option selected
        newIcon = QIcon(createEmptySlotPixmap(m_boardBackgroundColor));
    } else {
        newIcon = QIcon(createColoredPegPixmap(brushColor));
    }
    activeSlotButton->setIcon(newIcon);

    activeSlotButton = nullptr; // Reset the active slot button for the next interaction.

    qDebug()<< this << "clicked color" << n; // Log the selected color.
}

// Slot to handle clicks on the row number labels.
// This function validates the current guess, evaluates it against the secret code,
// displays feedback, and advances the game state.
// @param row The 1-indexed row number that was clicked.
void MainWindow::onRowLabelClicked(int row)
{
    // Ensure that only the currently active row can be confirmed.
    if (row != activeRow) {
        qDebug() << "Clicked on inactive row label:" << row;
        return; // Ignore clicks on inactive rows.
    }

    qDebug() << "Confirming row" << row;

    // Check if all 4 color slots in the current active row have been filled by the player.
    bool rowComplete = true;
    // chosenColors is 0-indexed, so we use (activeRow - 1) to access the current row.
    for (int i = 0; i < 4; ++i) {
        if (chosenColors[activeRow - 1][i].isEmpty()) {
            rowComplete = false; // Found an empty slot, so the row is not complete.
            break;
        }
    }

    // If the row is not complete, show a warning message to the user.
    if (!rowComplete) {
        QMessageBox::warning(this, "Incomplete Row", "<span style='color: white;'>Please fill all 4 color slots in the current row before confirming!</span>");
        return;
    }

    // --- MASTERMIND EVALUATION LOGIC ---
    // Initialize counters for black and white pegs.
    int blackPegs = 0;
    int whitePegs = 0;

    // Create mutable copies of the player's guess and the secret code for evaluation.
    // This allows modifying them to mark 'used' pegs without affecting original data.
    QVector<QString> guessCopy = chosenColors[activeRow - 1]; // Player's guess for the current row.
    QVector<QString> secretCodeCopy = secretCode; // The secret code.

    // First pass: Identify and count 'black pegs' (correct color in correct position).
    // Mark these pegs as 'used' in the copies to prevent double-counting.
    for (int i = 0; i < 4; ++i) {
        if (guessCopy[i] == secretCodeCopy[i]) {
            blackPegs++;
            guessCopy[i] = "used_guess"; // Mark guess peg as used.
            secretCodeCopy[i] = "used_secret"; // Mark secret peg as used.
        }
    }

    // Second pass: Identify and count 'white pegs' (correct color in wrong position).
    // Iterate through the remaining (un-used) guess pegs.
    for (int i = 0; i < 4; ++i) {
        if (guessCopy[i] != "used_guess") { // Only consider guess pegs not already counted as black.
            // Compare with all remaining (un-used) secret code pegs.
            for (int j = 0; j < 4; ++j) {
                if (secretCodeCopy[j] != "used_secret" && guessCopy[i] == secretCodeCopy[j]) {
                    whitePegs++; // Found a white peg.
                    secretCodeCopy[j] = "used_secret"; // Mark secret peg as used.
                    break; // Move to the next guess peg, as this one is now accounted for.
                }
            }
        }
    }

    // Clear previous evaluation results for the active row before storing new ones.
    evaluationResults[activeRow - 1].fill("");

    // Store the black peg results first in the evaluationResults array.
    int evalCol = 0;
    for (int i = 0; i < blackPegs; ++i) {
        evaluationResults[activeRow - 1][evalCol] = "black";
        evalCol++;
    }
    // Then store the white peg results.
    for (int i = 0; i < whitePegs; ++i) {
        evaluationResults[activeRow - 1][evalCol] = "white";
        evalCol++;
    }

    qDebug() << "Evaluation for row" << activeRow << ":" << evaluationResults[activeRow - 1];

    // --- DRAW FEEDBACK PEGS ON THE UI ---
    // Iterate through the evaluation results for the current row and draw corresponding pegs.
    for (int i = 0; i < 4; ++i) {
        QString pegType = evaluationResults[activeRow - 1][i];
        QLabel* feedbackLabel = feedbackLabels[activeRow - 1][i];

        if (pegType == "black") {
            feedbackLabel->setPixmap(createColoredPegPixmap(Qt::black));
        } else if (pegType == "white") {
            feedbackLabel->setPixmap(createColoredPegPixmap(Qt::white));
        } else {
            feedbackLabel->setPixmap(createEmptySlotPixmap(m_boardBackgroundColor));
        }
    }


    // --- GAME PROGRESSION LOGIC ---
    // After evaluation, check if the game should end or proceed to the next row.
    if (blackPegs == 4) {
        m_gameOver = true; // Game is over
        displaySecretCodeInFrame(); // Display the secret code in the dedicated frame

        int elapsedMilliseconds = gameStartTime.elapsed();
        int minutes = (elapsedMilliseconds / 1000) / 60;
        int seconds = (elapsedMilliseconds / 1000) % 60;

        QPair<int, int> totalResults = updatePlayerTotalResults(m_playerName, true); // Update and get total results
        qDebug() << "Win: Total Solved:" << totalResults.first << ", Total Failed:" << totalResults.second;

        double solvedPercent = (totalResults.first + totalResults.second > 0) ? (static_cast<double>(totalResults.first) / (totalResults.first + totalResults.second)) * 100.0 : 0.0;
        qDebug() << "Win: Solved Percent:" << solvedPercent;

        QMessageBox::information(this, "Congratulations!",
                                 QString("<span style='color: white;'>Congratulations, %1! You found the combination in %2 minutes and %3 seconds!</span><br><br><span style='color: white;'>Total Games: Solved=%4, Failed=%5 (%6 % Solved)</span>").arg(m_playerName).arg(minutes).arg(seconds).arg(totalResults.first).arg(totalResults.second).arg(floor(solvedPercent*10)/10));
        std::optional<ScoreEntry> newEntry = saveResultsToCsv(); // Save results on win

        if (newEntry) {
            ScoreTableDialog dialog(this);
            connect(&dialog, &ScoreTableDialog::gameRecordSelected, this, &MainWindow::reconstructBoardFromRecord);
            dialog.loadScores(m_entropy, newEntry);
            dialog.exec();
        }

        // Hide the "OK" label for the winning row
        if (activeRow > 0 && activeRow <= rowButtons.size() && rowButtons[activeRow - 1]) {
            rowButtons[activeRow - 1]->setVisible(false);
        }
        // on_actionNew_game_triggered(); // Do not automatically start a new game
    }
    else if (activeRow == totalRows) { // If this was the last row and not won, the game is over.
        m_gameOver = true; // Game is over
        displaySecretCodeInFrame(); // Display the secret code in the dedicated frame

        QPair<int, int> totalResults = updatePlayerTotalResults(m_playerName, false); // Update and get total results
        qDebug() << "Loss: Total Solved:" << totalResults.first << ", Total Failed:" << totalResults.second;
        double solvedPercent = (totalResults.first + totalResults.second > 0) ? (static_cast<double>(totalResults.first) / (totalResults.first + totalResults.second)) * 100.0 : 0.0;
        qDebug() << "Loss: Solved Percent:" << solvedPercent;

        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Game Over");
        msgBox.setText(QString("<span style='color: white;'>%1, you unfortunatelly failed to find the mega top secret combination!</span><br><br><span style='color: white;'>Total Games: Solved=%2, Failed=%3 (%4 % Solved)</span>").arg(m_playerName).arg(totalResults.first).arg(totalResults.second).arg(floor(solvedPercent*10)/10));

        // Create a pixmap to draw the secret combination (for the message box only)
        QPixmap secretPixmapForMsgBox(200, 50); // Adjust size as needed
        secretPixmapForMsgBox.fill(Qt::transparent); // Start with a transparent background

        QPainter painter(&secretPixmapForMsgBox);
        painter.setRenderHint(QPainter::Antialiasing);

        int circleSize = 40;
        int spacing = 10;
        for (int i = 0; i < secretCode.size(); ++i) {
            QColor color(secretCode[i]);
            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 2)); // Use a border here for clarity in the message box
            painter.drawEllipse(i * (circleSize + spacing), (secretPixmapForMsgBox.height() - circleSize) / 2, circleSize, circleSize);
        }
        painter.end();

        // Convert QPixmap to Base64
        QByteArray byteArray;
        QBuffer buffer(&byteArray);
        buffer.open(QIODevice::WriteOnly);
        secretPixmapForMsgBox.save(&buffer, "PNG"); // You can choose other formats like JPG if preferred
        QString base64Pixmap = QString::fromLatin1(byteArray.toBase64().data());

//      QString informativeText = "The secret combination was:<br><img src=\"data:image/png;base64," + base64Pixmap + "\"/>";
        QString informativeText = "<span style='color: white;'>The secret combination was:</span><br><br><img src=\"data:image/png;base64," + base64Pixmap + "\"/>";
        msgBox.setInformativeText(informativeText);
        msgBox.setTextFormat(Qt::RichText); // Enable HTML rendering for informative text

        msgBox.exec();

        // Hide the "OK" label for the last row
        if (activeRow > 0 && activeRow <= rowButtons.size() && rowButtons[activeRow - 1]) {
            rowButtons[activeRow - 1]->setVisible(false);
        }

        // Disable all slot buttons to prevent further guesses
        //for (QPushButton* button : slotButtons) {
        //    button->setEnabled(false);
        //}
        // saveResultsToCsv(); // Do not save results on loss
        // TODO: Implement game reset or final score display.
    } else {
        // Otherwise, advance to the next playable row.
        setActiveRow(activeRow + 1);
    }
}

void MainWindow::on_actionConfiguration_triggered()
{
    ConfigurationDialog dialog(this);
    dialog.setEntropy(m_entropy);
    dialog.setPlayerName(m_playerName);
    if (dialog.exec() == QDialog::Accepted) {
        int newEntropy = dialog.entropy();
        if (newEntropy != m_entropy) {
            drawBoard(newEntropy);
        }
        m_playerName = dialog.playerName();
        on_actionNew_game_triggered(); // Start a new game after configuration is accepted
    }
}

void MainWindow::on_actionQuit_triggered()
{
    QApplication::instance()->quit();
}

void MainWindow::on_actionGame_rules_triggered()
{
    QMessageBox::information(this, "Game Rules", "<span style='color: white;'>The computer has selected a secret code of 4 colors. <br>"
                                                  "You have a number of chances to guess the code.<br><br>"
                                                  "OK button on left of each row enters current row. <br><br>"
                                                  "After each guess, you will be given feedback:<br>"
                                                  "- A black peg for each correct color in the correct position.<br>"
                                                  "- A white peg for each correct color in the wrong position.<br><br>"
                                                  "Good luck!</span>");}

void MainWindow::on_actionAbout_triggered()
{
    QMessageBox::about(this, "About Mastermind", "<span style='color: white;'>This is a Mastermind game, written in Qt C++ (https://www.qt.io/)<br>"
                                                 ", using AI (gemini-3.5-flash-lite)<br><br>"
                                                 "Version 2026.12.25.1<br><br>"
                                                 "Github: https://github.com/zvone-cu/Mastermind<br><br>"
                                                 "Author email/paypal: zvone.cu@gmail.com</span>");

}

void MainWindow::on_actionScore_table_triggered()
{
    const QString CSV_HEADER = "Player Name,Entropy,Number of Steps,Duration (seconds),Date and Time,Secret Combination,Chosen Colors,Evaluation Results";
    QFile file(getResultsFilePath());

    // 1. Read all existing records
    if (!file.exists()) {
        QMessageBox::information(this, "Score Table", "<span style='color: white;'>No score data found. Play a game and win to create entries!</span>");
        return;
    }

    ScoreTableDialog dialog(this);
    connect(&dialog, &ScoreTableDialog::gameRecordSelected, this, &MainWindow::reconstructBoardFromRecord);
    dialog.loadScores(m_entropy);
    dialog.exec();
}

void MainWindow::on_actionPlayer_table_triggered()
{
    QFile file(getPlayersTotalResultsFilePath());

    if (!file.exists()) {
        QMessageBox::information(this, "Player Table", "<span style='color: white;'>No player data found. Play a game to create entries!</span>");
        return;
    }

    PlayerTableDialog dialog(this);
    dialog.exec();
}

void MainWindow::on_actionNew_game_triggered()
{
    clearSecretCodeFrame(); // Clear the secret code display area
    // Redraw the board to reset the game and generate a new secret code

//  this->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    drawBoard(m_entropy);

//  this->setFixedSize(this->width(), this->height());

    gameStartTime.start(); // Start the timer for the new game
}

void MainWindow::on_actionQuit_current_game_triggered()
{
    m_gameOver = true; // Game is over
    qDebug() << "Quit current game triggered.";

    // Display the secret code
    displaySecretCodeInFrame();

    // Save the current game results as a "quit" scenario (effectively a loss)
    // saveResultsToCsv();

    QPair<int, int> totalResults = updatePlayerTotalResults(m_playerName, false); // Update and get total results
    qDebug() << "Quit Game: Total Solved:" << totalResults.first << ", Total Failed:" << totalResults.second;
    double solvedPercent = (totalResults.first + totalResults.second > 0) ? (static_cast<double>(totalResults.first) / (totalResults.first + totalResults.second)) * 100.0 : 0.0;
    qDebug() << "Quit Game: Solved Percent:" << solvedPercent;


    // You might also want to disable the row buttons
    // However, currently, row buttons are created dynamically inside drawBoard
    // so there's no direct member variable to access all of them.
    // For now, just disabling the slot buttons is a good start.

    QMessageBox::information(this, "Game Quit", QString("<span style='color: white;'>The current game has been quit. </span><br/><span style='color: white;'>The secret combination is now revealed.</span><br><br><span style='color: white;'>Total Games: Solved=%1, Failed=%2 (%3 % Solved)</span>").arg(totalResults.first).arg(totalResults.second).arg(floor(solvedPercent*10)/10));

}

QPixmap MainWindow::createEmptySlotPixmap(const QColor &fillColor)
{
    QPixmap pixmap(50, 50);
    pixmap.fill(Qt::transparent); // Transparent background

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw the main circle (slot)
    painter.setBrush(fillColor);
    painter.setPen(QPen(DarkBrownBorderColor, 2)); // Thin dark brown border
    painter.drawEllipse(5, 5, 40, 40); // Circle of 40x40 with 5px padding

    // Draw a small dark brown circle in the center
    painter.setBrush(DarkBrownBorderColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(20, 20, 10, 10); // Centered, 10x10 circle

    painter.end();
    return pixmap;
}

QPixmap MainWindow::createColoredPegPixmap(const QColor &pegColor)
{
    QPixmap pixmap(50, 50);
    pixmap.fill(Qt::transparent); // Transparent background

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw the main circle (slot)
    painter.setBrush(m_boardBackgroundColor);
    painter.setPen(QPen(DarkBrownBorderColor, 2)); // Thin dark brown border for the slot
    painter.drawEllipse(5, 5, 40, 40); // Slot circle

    // Draw the smaller colored peg on top
    painter.setBrush(pegColor);
    painter.setPen(Qt::NoPen); // No border for the peg
    painter.drawEllipse(10, 10, 30, 30); // Smaller peg circle

    painter.end();
    return pixmap;
}

QPixmap MainWindow::createNoColorPixmap()
{
    QPixmap pixmap(50, 50);
    pixmap.fill(Qt::transparent); // Transparent background

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw the main circle (slot) with board background color
    painter.setBrush(m_boardBackgroundColor);
    painter.setPen(QPen(DarkBrownBorderColor, 2)); // Thin dark brown border for the slot
    painter.drawEllipse(5, 5, 40, 40); // Slot circle

    // Draw two orthogonal dark brown lines (an 'X')
    painter.setPen(QPen(DarkBrownBorderColor, 2)); // Dark brown lines, 2px thick
    painter.drawLine(15, 15, 35, 35); // Top-left to bottom-right
    painter.drawLine(35, 15, 15, 35); // Top-right to bottom-left

    painter.end();
    return pixmap;
}

void MainWindow::clearSecretCodeFrame()
{
    if (ui->secretCodeFrame->layout()) {
        clearLayout(ui->secretCodeFrame->layout());
    }
}

void MainWindow::displaySecretCodeInFrame()
{
    clearSecretCodeFrame(); // Clear any previous content

    int frameHeight = ui->secretCodeFrame->height();
    int frameWidth = ui->secretCodeFrame->width();

    if (frameHeight <= 0 || frameWidth <= 0) {
        qDebug() << "secretCodeFrame has invalid dimensions: " << frameWidth << "x" << frameHeight;
        return; // Cannot draw if frame has no size
    }

    QPixmap secretCombinationPixmap(frameWidth, frameHeight);
    secretCombinationPixmap.fill(Qt::transparent); // Start with a transparent background

    QPainter painter(&secretCombinationPixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Target circle size for feedback pegs is effectively around 18-20px after scaling.
    int targetCircleDiameter = 40; // To match the size of other drawn circles in the main board
    int spacing = 40;
    int totalCirclesWidth = secretCode.size() * targetCircleDiameter + (secretCode.size() - 1) * spacing;

    // Adjust circleDiameter if it doesn't fit the frame width
    int circleDiameter = targetCircleDiameter;
    if (totalCirclesWidth > frameWidth) {
        circleDiameter = (frameWidth - (secretCode.size() - 1) * spacing) / secretCode.size();
        if (circleDiameter <= 0) circleDiameter = 1;
        totalCirclesWidth = secretCode.size() * circleDiameter + (secretCode.size() - 1) * spacing;
    }
    int startX = (frameWidth - totalCirclesWidth) / 2; // Center the circles horizontally
    int startY = (frameHeight - circleDiameter) / 2;    // Center the circles vertically

    for (int i = 0; i < secretCode.size(); ++i) {
        QColor color(secretCode[i]);
        int currentX = startX + i * (circleDiameter + spacing);
        int currentY = startY;

        // Draw the outer black circle
        painter.setBrush(Qt::transparent); // No fill for the outer circle
        painter.setPen(QPen(Qt::black, 2)); // Thin black border
        painter.drawEllipse(currentX, currentY, circleDiameter, circleDiameter);

        // Draw the inner colored peg
        int innerDiameter = circleDiameter - 10;
        int innerX = currentX + 5; // 5px padding on each side (diameter difference / 2)
        int innerY = currentY + 5; // 5px padding on each side (diameter difference / 2)
        painter.setBrush(color);
        painter.setPen(Qt::NoPen); // No border for the inner colored peg
        painter.drawEllipse(innerX, innerY, innerDiameter, innerDiameter);
    }
    painter.end();

    QLabel *secretDisplayLabel = new QLabel(ui->secretCodeFrame);
    secretDisplayLabel->setPixmap(secretCombinationPixmap);
    secretDisplayLabel->setAlignment(Qt::AlignCenter);

    // Add the label to the secretCodeFrame's layout
    if (ui->secretCodeFrame->layout()) {
        ui->secretCodeFrame->layout()->addWidget(secretDisplayLabel);
    }
}

void MainWindow::reconstructBoardFromRecord(QString secretCodeStr, QString chosenColorsStr, QString evaluationResultsStr)
{
    // 1. Parse the input strings
    this->secretCode = QVector<QString>::fromList(secretCodeStr.split(';'));

    QVector<QVector<QString>> chosenColorsData;
    QStringList chosenRows = chosenColorsStr.split('|');
    for (const QString& row : chosenRows) {
        chosenColorsData.append(QVector<QString>::fromList(row.split(';')));
    }

    QVector<QVector<QString>> evaluationResultsData;
    QStringList evalRows = evaluationResultsStr.split('|');
    for (const QString& row : evalRows) {

        evaluationResultsData.append(QVector<QString>::fromList(row.split(';')));
    }

     qDebug() << "chosenColorsData:" << chosenColorsData;
     qDebug() << "evaluationResultsData:" << evaluationResultsData;

    // 2. Clear the current board state
    clearLayout(ui->gridLayout);
    clearSecretCodeFrame();
    slotButtons.clear();
    feedbackLabels.clear();
    rowButtons.clear();
    activeRow = 0; // No active row in view-only mode

    int numRows = chosenColorsData.size();

    // Set a fixed minimum width for the gap column in the grid layout to create visual separation.
    ui->gridLayout->setColumnMinimumWidth(5, 20);

    // 3. Redraw the board from the record
    for (int i = 0; i < numRows; i++) {
        // "OK" label (not clickable, hidden)
        QPushButton* rowButton = new QPushButton("OK");
        rowButton->setStyleSheet("color: black; font-weight: bold; border: none; background: transparent; font-size: 18px;");
        rowButton->setVisible(false); // Hidden in view mode
        ui->gridLayout->addWidget(rowButton, i, 0, Qt::AlignCenter);

        // Guessed colors
        QFrame* guessCodeFrame = new QFrame();
        QHBoxLayout* guessCodeLayout = new QHBoxLayout(guessCodeFrame);
        guessCodeLayout->setContentsMargins(2, 2, 2, 2);
        guessCodeLayout->setSpacing(2);
        guessCodeFrame->setStyleSheet("QFrame { border: 1px solid #5C3317; border-radius: 5px; background-color: transparent; }");
        ui->gridLayout->addWidget(guessCodeFrame, i, 1, 1, 4);

        for (int j = 0; j < 4; j++) {
            QPushButton* b = new QPushButton();
            QIcon icon;

            if (j < chosenColorsData[i].size() && !chosenColorsData[i][j].isEmpty()) {
                // --- Robust Validation Step ---
                // Dynamically populate a local map of valid colors from allColors for consistency.
                QMap<QString, QColor> colorMap;
                for (const QString& ac : allColors) {
                    colorMap[ac.toLower()] = QColor(ac);
                }

                QString colorName = chosenColorsData[i][j].toLower();
                QColor finalColor;

                if (colorMap.contains(colorName)) {
                    finalColor = colorMap.value(colorName);
                } else {
                    // If the colorName is not in our valid map (e.g., it's "black" or "white"),
                    // this is proof of corrupt data. Draw magenta as an undeniable debug signal.
                    finalColor = Qt::magenta;
                }
                icon = QIcon(createColoredPegPixmap(finalColor));

            } else {
                icon = QIcon(createEmptySlotPixmap(m_boardBackgroundColor));
            }

            b->setIcon(icon);
            b->setIconSize(QSize(50, 50));
            b->setStyleSheet("border: none; padding: 0px;");
 //         b->setEnabled(false); // Disable interaction
            guessCodeLayout->addWidget(b);
        }

        // Evaluation results
        QFrame* feedbackFrame = new QFrame();
        QHBoxLayout* feedbackLayout = new QHBoxLayout(feedbackFrame);
        feedbackLayout->setContentsMargins(2, 2, 2, 2);
        feedbackLayout->setSpacing(2);
        feedbackFrame->setStyleSheet("QFrame { border: 1px solid #5C3317; border-radius: 5px; background-color: transparent; }");
        ui->gridLayout->addWidget(feedbackFrame, i, 6, 1, 4);

        for (int k = 0; k < 4; k++) {
            QLabel* feedbackLabel = new QLabel();
            feedbackLabel->setStyleSheet("border: none; padding: 0px;");
            QPixmap pixmap;
            if (k < evaluationResultsData[i].size() && !evaluationResultsData[i][k].isEmpty()) {
                if (evaluationResultsData[i][k] == "black") {
                    pixmap = createColoredPegPixmap(Qt::black);
                } else if (evaluationResultsData[i][k] == "white") {
                    pixmap = createColoredPegPixmap(Qt::white);
                } else {
                    pixmap = createEmptySlotPixmap(m_boardBackgroundColor);
                }
            } else {
                pixmap = createEmptySlotPixmap(m_boardBackgroundColor);
            }
            feedbackLabel->setPixmap(pixmap);
            feedbackLayout->addWidget(feedbackLabel);
        }
    }

    // 4. Display the secret code at the top
    displaySecretCodeInFrame();
}

std::optional<ScoreEntry> MainWindow::saveResultsToCsv()
{
    const int MAX_RECORDS_PER_ENTROPY = 20;
    const QString CSV_HEADER = "Player Name,Entropy,Number of Steps,Duration (seconds),Date and Time,Secret Combination,Chosen Colors,Evaluation Results";
    QFile file(getResultsFilePath());

    // 1. Read all existing records

    // 1. Read all existing records
    QVector<ScoreEntry> allExistingScores;
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString headerLine = in.readLine(); // Read and discard header
        while (!in.atEnd()) {
            QString line = in.readLine();
            allExistingScores.append(ScoreEntry::parseScoreEntry(line));
        }
        file.close();
    }

    // 2. Prepare the new score entry
    ScoreEntry newEntry;
    newEntry.playerName = m_playerName;
    newEntry.entropy = m_entropy;
    newEntry.numberOfSteps = activeRow; // Number of steps is the activeRow when game ends (on win)
    newEntry.durationSeconds = gameStartTime.elapsed() / 1000;
    newEntry.dateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    newEntry.secretCombination = secretCode.toList().join(";");
    // Prepare data for chosenColors and evaluationResults
    QString chosenColorsStr;
    for (int i = 0; i < activeRow; ++i) { // Iterate up to activeRow (number of steps taken)
        if (i > 0) chosenColorsStr += "|";
        chosenColorsStr += chosenColors[i].toList().join(";");
    }

    QString evaluationResultsStr;
    for (int i = 0; i < activeRow; ++i) { // Iterate up to activeRow (number of steps taken)
        if (i > 0) evaluationResultsStr += "|";
        evaluationResultsStr += evaluationResults[i].toList().join(";");
    }
    // ...
    newEntry.chosenColors = chosenColorsStr;
    newEntry.evaluationResults = evaluationResultsStr;

    // 3. Separate scores by entropy and add the new entry to its group
    QVector<ScoreEntry> currentEntropyScores;
    QVector<ScoreEntry> otherEntropyScores;

    for (const ScoreEntry& entry : allExistingScores) {
        if (entry.entropy == m_entropy) {
            currentEntropyScores.append(entry);
        } else {
            otherEntropyScores.append(entry);
        }
    }
    currentEntropyScores.append(newEntry); // Always add the new entry initially

    // 4. Sort and manage records for the current entropy
    std::sort(currentEntropyScores.begin(), currentEntropyScores.end(), [](const ScoreEntry &a, const ScoreEntry &b) {
        if (a.numberOfSteps != b.numberOfSteps) {
            return a.numberOfSteps < b.numberOfSteps; // Fewer steps is better
        }
        return a.durationSeconds < b.durationSeconds; // Then, less duration is better
    });

    bool isNewEntryInTop = false;
    for (int i = 0; i < qMin(currentEntropyScores.size(), MAX_RECORDS_PER_ENTROPY); ++i) {
        if (currentEntropyScores[i] == newEntry) {
            isNewEntryInTop = true;
            break;
        }
    }

    // Trim to MAX_RECORDS_PER_ENTROPY if necessary, keeping the best scores
    while (currentEntropyScores.size() > MAX_RECORDS_PER_ENTROPY) {
        currentEntropyScores.removeLast(); // Remove the worst score
    }

    // 5. Rewrite the CSV file
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "Could not open mastermind_results.csv for writing (truncate):" << file.errorString();
        return std::nullopt;
    }

    QTextStream out(&file);
    out << CSV_HEADER << "\n"; // Write header

    // Write scores for other entropies first
    for (const ScoreEntry& entry : otherEntropyScores) {
        out << entry.toCsvLine() << "\n";
    }

    // Write processed scores for the current entropy
    for (const ScoreEntry& entry : currentEntropyScores) {
        out << entry.toCsvLine() << "\n";
    }

    file.close();
    qDebug() << "Game results saved and sorted to mastermind_results.csv";

    if (isNewEntryInTop) {
        return newEntry;
    } else {
        return std::nullopt;
    }
}

QPair<int, int> MainWindow::updatePlayerTotalResults(const QString& playerName, bool solved)
{
    const QString TOTAL_RESULTS_CSV_PATH = getPlayersTotalResultsFilePath(); // Assuming a similar helper exists or I'll define it
    const QString CSV_HEADER = "player_name,solved,failed";

    QMap<QString, QPair<int, int>> playerResults;

    // 1. Read existing data
    QFile file(TOTAL_RESULTS_CSV_PATH);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString headerLine = in.readLine(); // Read and discard header
        while (!in.atEnd()) {
            QString line = in.readLine();
            QStringList fields = line.split(',');
            if (fields.size() == 3) {
                playerResults[fields[0]] = qMakePair(fields[1].toInt(), fields[2].toInt());
            }
        }
        file.close();
    }

    // 2. Update current player's results
    QPair<int, int> currentResults = playerResults.value(playerName, qMakePair(0, 0));
    if (solved) {
        currentResults.first++; // Increment solved count
    } else {
        currentResults.second++; // Increment failed count
    }
    playerResults[playerName] = currentResults;

    // 3. Write updated data back to CSV
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "Could not open players_total_results.csv for writing:" << file.errorString();
        return qMakePair(0, 0); // Return default if write fails
    }

    QTextStream out(&file);
    out << CSV_HEADER << "\n";
    for (auto it = playerResults.constBegin(); it != playerResults.constEnd(); ++it) {
        out << it.key() << "," << it.value().first << "," << it.value().second << "\n";
    }
    file.close();

    qDebug() << "Player total results updated for" << playerName << ": Solved=" << currentResults.first << ", Failed=" << currentResults.second;
    return currentResults;
}


