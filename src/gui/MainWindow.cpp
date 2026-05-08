#include "gui/MainWindow.h"
#include "core/ConverterService.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>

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
    // From-format selector above input
    fromCombo = new QComboBox(this);
    fromCombo->addItems({"JSON", "YAML", "TOML"});
    inputField = new QPlainTextEdit(this);
    inputField->setPlaceholderText("Paste your input here...");
    leftPanelLayout->addWidget(inputLabel);
    leftPanelLayout->addWidget(fromCombo);
    leftPanelLayout->addWidget(inputField);

    // Right panel: Output
    QVBoxLayout* rightPanelLayout = new QVBoxLayout();
    QLabel* outputLabel = new QLabel("<b>Output</b>");
    // To-format selector above output
    toCombo = new QComboBox(this);
    toCombo->addItems({"JSON", "YAML", "TOML"});
    outputField = new QPlainTextEdit(this);
    outputField->setPlaceholderText("Converted output will appear here...");
    outputField->setReadOnly(true);
    rightPanelLayout->addWidget(outputLabel);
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
}

MainWindow::~MainWindow() {}

void MainWindow::onInputTextChanged() {
    // Placeholder for future conversion logic
    // When conversion service is ready, will convert input to output
    // outputField->setPlainText(convertedText);
}

void MainWindow::onConvertClicked() {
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
}

} // namespace gui
