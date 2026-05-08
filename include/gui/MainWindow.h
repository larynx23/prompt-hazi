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

private:
    QPlainTextEdit* inputField;    // Left panel: input
    QPlainTextEdit* outputField;   // Right panel: output
    QComboBox* fromCombo;         // Select input format
    QComboBox* toCombo;           // Select output format
    QPushButton* convertButton;   // Trigger conversion
};

} // namespace gui
