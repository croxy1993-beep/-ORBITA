#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QProgressBar>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onAddAppId();
    void onFetchOnlineFix();
    void onToggleActive(bool checked);
    void onNavigate(int index);

private:
    QWidget* buildSidebar();
    QWidget* buildCenter();
    QWidget* buildRightPanel();

    QLineEdit *appIdEdit;
    QLineEdit *depotEdit;
    QLineEdit *tokenEdit;
    QLineEdit *searchEdit;
    QListWidget *activityList;
    QPushButton *activeToggle;
    QProgressBar *progressBar;
    QString steamPath;
    QString luaDir;
    void loadExistingLua();
};
