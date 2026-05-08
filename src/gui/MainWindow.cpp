#include "gui/MainWindow.h"
#include "core/ConverterService.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>
#include <QFileDialog>
#include <QFile>
#include <QApplication>
#include <QClipboard>
#include <QMessageBox>

namespace gui {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("JSON-YAML-TOML Format Converter");
    setGeometry(100, 100, 1400, 700);

    // Central widget
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // Title label
    QLabel* titleLabel = new QLabel("<b>Format Converter</b>");
    mainLayout->addWidget(titleLabel);

    // Horizontal layout for two panels
    QHBoxLayout* panelLayout = new QHBoxLayout();

    // Left panel: Input
    QVBoxLayout* leftPanelLayout = new QVBoxLayout();
    QLabel* inputLabel = new QLabel("<b>Input (JSON/YAML/TOML)</b>");
    // Top row: label + import + copy
    QHBoxLayout* leftTopRow = new QHBoxLayout();
    leftTopRow->addWidget(inputLabel);
    leftTopRow->addStretch(1);
    importButton = new QPushButton("Import", this);
    copyLeftButton = new QPushButton("Copy", this);
    leftTopRow->addWidget(importButton);
    leftTopRow->addWidget(copyLeftButton);

    // From-format selector below the top row
    fromCombo = new QComboBox(this);
    fromCombo->addItems({"JSON", "YAML", "TOML"});

    inputField = new QPlainTextEdit(this);
    inputField->setPlaceholderText("Paste your input here...");

    leftPanelLayout->addLayout(leftTopRow);
    leftPanelLayout->addWidget(fromCombo);
    leftPanelLayout->addWidget(inputField);

    // Right panel: Output
    QVBoxLayout* rightPanelLayout = new QVBoxLayout();
    QLabel* outputLabel = new QLabel("<b>Output</b>");
    // Top row: label + copy + download
    QHBoxLayout* rightTopRow = new QHBoxLayout();
    rightTopRow->addWidget(outputLabel);
    rightTopRow->addStretch(1);
    copyRightButton = new QPushButton("Copy", this);
    downloadButton = new QPushButton("Download", this);
    rightTopRow->addWidget(copyRightButton);
    rightTopRow->addWidget(downloadButton);

    // To-format selector below the top row
    toCombo = new QComboBox(this);
    toCombo->addItems({"JSON", "YAML", "TOML"});

    outputField = new QPlainTextEdit(this);
    outputField->setPlaceholderText("Converted output will appear here...");
    outputField->setReadOnly(true);
    rightPanelLayout->addLayout(rightTopRow);
    rightPanelLayout->addWidget(toCombo);
    rightPanelLayout->addWidget(outputField);

    // Add panels to horizontal layout with equal stretch
    panelLayout->addLayout(leftPanelLayout, 1);
    panelLayout->addLayout(rightPanelLayout, 1);

    mainLayout->addLayout(panelLayout);
        // Convert button below panels
        convertButton = new QPushButton("Convert", this);
        convertButton->setFixedHeight(36);
        QHBoxLayout* btnLayout = new QHBoxLayout();
        btnLayout->addStretch(1);
        btnLayout->addWidget(convertButton);
        btnLayout->addStretch(1);
        mainLayout->addLayout(btnLayout);
    setCentralWidget(centralWidget);

    // Connect input change signal to conversion slot
        connect(inputField, &QPlainTextEdit::textChanged,
            this, &MainWindow::onInputTextChanged);
        connect(convertButton, &QPushButton::clicked,
            this, &MainWindow::onConvertClicked);
        connect(importButton, &QPushButton::clicked,
            this, &MainWindow::onImportClicked);
        connect(copyLeftButton, &QPushButton::clicked,
            this, &MainWindow::onCopyLeftClicked);
        connect(copyRightButton, &QPushButton::clicked,
            this, &MainWindow::onCopyRightClicked);
        connect(downloadButton, &QPushButton::clicked,
            this, &MainWindow::onDownloadClicked);
}

MainWindow::~MainWindow() {}

void MainWindow::onInputTextChanged() {
    // Placeholder for future conversion logic
    // When conversion service is ready, will convert input to output
    // outputField->setPlainText(convertedText);
}

void MainWindow::onConvertClicked() {
    try {
        core::ConverterService service;
        const QString in = inputField->toPlainText();
        std::string input = in.toStdString();

        int fromIdx = fromCombo->currentIndex();
        int toIdx = toCombo->currentIndex();

        core::FormatType from = core::FormatType::Json;
        core::FormatType to = core::FormatType::Json;
        switch (fromIdx) {
            case 0: from = core::FormatType::Json; break;
            case 1: from = core::FormatType::Yaml; break;
            case 2: from = core::FormatType::Toml; break;
        }
        switch (toIdx) {
            case 0: to = core::FormatType::Json; break;
            case 1: to = core::FormatType::Yaml; break;
            case 2: to = core::FormatType::Toml; break;
        }

        std::string result = service.convert(input, from, to);
        outputField->setPlainText(QString::fromStdString(result));
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "Conversion failed", QString::fromUtf8(ex.what()));
    }
}

void MainWindow::onImportClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Import file", QString(), "All Files (*.*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Import failed", "Could not open file for reading.");
        return;
    }
    QByteArray data = file.readAll();
    inputField->setPlainText(QString::fromUtf8(data));
}

void MainWindow::onCopyLeftClicked() {
    QClipboard* cb = QApplication::clipboard();
    cb->setText(inputField->toPlainText());
}

void MainWindow::onCopyRightClicked() {
    QClipboard* cb = QApplication::clipboard();
    cb->setText(outputField->toPlainText());
}

void MainWindow::onDownloadClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save output", QString(), "All Files (*.*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save failed", "Could not open file for writing.");
        return;
    }
    QByteArray data = outputField->toPlainText().toUtf8();
    file.write(data);
}

} // namespace gui
