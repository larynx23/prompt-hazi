#pragma once

#include <QMainWindow>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QPushButton>

namespace gui {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onInputTextChanged();
    void onConvertClicked();
    void onImportClicked();
    void onCopyLeftClicked();
    void onCopyRightClicked();
    void onDownloadClicked();

private:
    QPlainTextEdit* inputField;    // Left panel: input
    QPlainTextEdit* outputField;   // Right panel: output
    QComboBox* fromCombo;         // Select input format
    QComboBox* toCombo;           // Select output format
    QPushButton* convertButton;   // Trigger conversion
    QPushButton* importButton;    // Import file into left input
    QPushButton* copyLeftButton;  // Copy left input to clipboard
    QPushButton* copyRightButton; // Copy right output to clipboard
    QPushButton* downloadButton;  // Save right output to file
};

} // namespace gui
