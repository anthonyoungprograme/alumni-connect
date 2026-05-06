#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include "alumni.h"
#include "student.h"
#include <vector>
#include <QString>
#include <string>
#include <cstddef>

// ---------------------------------------------------------------------------
// Generic trim helper. Removes leading and trailing whitespace from any
// string-like type that supports size(), operator[], and substr(start, len).
// Works with std::string and std::wstring out of the box.
// ---------------------------------------------------------------------------
template <typename StringT>
StringT trimmed(const StringT& s)
{
    const auto isSpace = [](typename StringT::value_type c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    };

    std::size_t start = 0;
    std::size_t end = s.size();

    while (start < end && isSpace(s[start])) {
        ++start;
    }
    while (end > start && isSpace(s[end - 1])) {
        --end;
    }

    return s.substr(start, end - start);
}

using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:

    void on_pushButton_exit_clicked();

    void on_pushButton_view_alumni_clicked();

    void on_pushButton_back_from_list_clicked();

    void on_alumniListWidget_itemClicked(QListWidgetItem *item); //when pressing the botton, the alumni profile will pop up

    void on_pushButton_back_profile_clicked();

    void on_pushButton_student_login_clicked();

    void on_pushButton_student_submit_clicked();

    void on_pushButton_back_from_student_clicked();

    void on_pushButton_match_clicked();

    void on_pushButton_edit_student_clicked();

    void on_pushButton_back_dashboard_clicked();

    void on_pushButton_back_match_clicked();

    void on_pushButton_alumni_login_clicked();

    void on_pushButton_back_from_alumni_clicked();

    void on_pushButton_alumni_submit_clicked();

    void on_pushButton_back_alumni_dashboard_clicked();

    void on_pushButton_edit_alumni_clicked();

    void on_pushButton_continue_clicked();




private:
    Ui::MainWindow *ui;

    vector<Alumni> alumniList; // store alumni list once, and reuse it everywhere
    Student currentStudent; // store the currently logged-in student's data

    // Helper: returns true if 'needle' appears in 'haystack', case-insensitive
    bool containsIgnoreCase(const std::string& haystack, const std::string& needle);

    // Helper: computes match score between currentStudent and an alumni
    int computeMatchScore(const Alumni& alumni);

    Alumni currentAlumnus;
    int currentAlumnusIndex = -1;  // -1 means "no alumnus submitted yet"

    // File I/O: persist alumni list to disk
    void saveAlumniToFile();
    void loadAlumniFromFile();
};
#endif // MAINWINDOW_H
