#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QFrame>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onNavigate(int index);
    void onSearchTextChanged(const QString &text);
    void onToggleActive(bool checked);

private:
    QWidget* buildSidebar();
    QWidget* buildCenter();
    QWidget* buildRightPanel();

    QLineEdit *searchEdit;
    QListWidget *activityList;
    QPushButton *activeToggle;
};
