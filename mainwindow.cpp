#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QApplication>
#include <QMessageBox>
#include "alumni.h"
#include <vector>
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <stdexcept>

using namespace std;


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentWidget(ui->page_welcome);

    // Try to load alumni from disk. If the file doesn't exist (first run)
    // or fails to parse, fall back to seed data so the demo always has
    // something to show.
    try {
        loadAlumniFromFile();
    }

    catch (const std::exception& e) {
        QMessageBox::warning(this, "Load Error",
                             QString("Could not load saved alumni data:\n%1\n\n"
                                     "Falling back to default data.").arg(e.what()));
        alumniList.clear();  // Defensive: discard any partial load
    }

    // Seed default alumni only if no data was loaded.
    if (alumniList.empty()) {
        alumniList.push_back(Alumni("Lusi Zhao", "Visual Arts", "Tencent",
                                    "Actress", "INFJ, Experienced in media and visual storytelling.",
                                    "University of Sydney"));
        alumniList.push_back(Alumni("Anyu Wang", "Photography", "Google",
                                    "Photographer", "ENTJ, Works on creative projects and digital imaging.",
                                    "University of Monash"));
        alumniList.push_back(Alumni("Ziyang Zhang", "Data Science", "Makera",
                                    "Business Consultant", "ENFP, Focuses on data, business support, and technical advising.",
                                    "University of Melbourne"));
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_exit_clicked()
{
    QApplication::quit();
}

void MainWindow::on_pushButton_back_from_list_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}

void MainWindow::on_pushButton_view_alumni_clicked()
{

    ui -> alumniListWidget -> clear();

    for (int i = 0; i < alumniList.size(); i++){
        QString item =
            QString::fromStdString(alumniList[i].getName()) + " - " +
            QString::fromStdString(alumniList[i].getCompany());

        ui -> alumniListWidget -> addItem(item);
    }

    ui->stackedWidget->setCurrentWidget(ui->page_alumni_list);
}

void MainWindow::on_pushButton_back_profile_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_alumni_list);
}


void MainWindow::on_alumniListWidget_itemClicked(QListWidgetItem *item)
{
    int row = ui->alumniListWidget->row(item);

    ui->label_name->setText(
        "Name: " + QString::fromStdString(alumniList[row].getName())
        );
    ui->label_major->setText(
        "Major: " + QString::fromStdString(alumniList[row].getMajor())
        );

    ui->label_company->setText(
        "Company: " + QString::fromStdString(alumniList[row].getCompany())
        );

    ui->label_job->setText(
        "Job Title: " + QString::fromStdString(alumniList[row].getJobTitle())
        );

    ui->label_description->setText(
        "Description: " + QString::fromStdString(alumniList[row].getDescription())
        );

    ui->stackedWidget->setCurrentWidget(ui->page_profile);
}

void MainWindow::on_pushButton_student_login_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_student_login);
}

void MainWindow::on_pushButton_student_submit_clicked()
{
    currentStudent.setName(trimmed(ui->lineEdit_student_name->text().toStdString()));
    currentStudent.setMajor(trimmed(ui->lineEdit_student_major->text().toStdString()));
    currentStudent.setInterest(trimmed(ui->lineEdit_student_interest->text().toStdString()));
    currentStudent.setCareerGoal(trimmed(ui->lineEdit_student_goal->text().toStdString()));
    currentStudent.setTargetTransferCollege(trimmed(ui->lineEdit_student_school->text().toStdString()));

    // Input validation: warn if name or major is empty
    if (currentStudent.getName().empty() || currentStudent.getMajor().empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please enter at least your name and major.");
        return;
    }

    // Build the welcome message for the dashboard
    QString welcome = "Welcome, " +
                      QString::fromStdString(currentStudent.getName()) +
                      "!\nMajor: " + QString::fromStdString(currentStudent.getMajor()) +
                      "\nInterest: " + QString::fromStdString(currentStudent.getInterest()) +
                      "\nCareer Goal: " + QString::fromStdString(currentStudent.getCareerGoal()) +
                      "\nTarget School: " + QString::fromStdString(currentStudent.getTargetTransferCollege());

    ui->label_dashboard_welcome->setText(welcome);

    // Go to the dashboard
    ui->stackedWidget->setCurrentWidget(ui->page_student_dashboard);
}

void MainWindow::on_pushButton_back_from_student_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}

void MainWindow::on_pushButton_match_clicked()
{
    // Build a vector of (score, index) pairs
    vector<std::pair<int, int>> scores;
    for (int i = 0; i < (int)alumniList.size(); i++) {
        int s = computeMatchScore(alumniList[i]);
        scores.push_back(std::make_pair(s, i));
    }

    // Sort by score descending (higher score first)
    std::sort(scores.begin(), scores.end(),
              [](const std::pair<int,int>& a, const std::pair<int,int>& b) {
                  return a.first > b.first;
              });

    // Build the result string for top 3
    QString result;
    int count = std::min(3, (int)scores.size());

    for (int i = 0; i < count; i++) {
        int idx = scores[i].second;
        int score = scores[i].first;

        result += QString::number(i + 1) + ". " +
                  QString::fromStdString(alumniList[idx].getName()) +
                  "  (Match Score: " + QString::number(score) + ")\n";
        result += "Major: " +
                  QString::fromStdString(alumniList[idx].getMajor()) + "\n";
        result += "Company: " +
                  QString::fromStdString(alumniList[idx].getCompany()) + "\n";
        result += "Job Title: " +
                  QString::fromStdString(alumniList[idx].getJobTitle()) + "\n";
        result += "School: " +
                  QString::fromStdString(alumniList[idx].getAlumniSchool()) + "\n";
        result += "Description: " +
                  QString::fromStdString(alumniList[idx].getDescription()) + "\n\n";
    }

    if (count == 0) {
        result = "No alumni in database.";
    }

    ui->textBrowser_match_result->setText(result);
    ui->stackedWidget->setCurrentWidget(ui->page_match_result);
}

void MainWindow::on_pushButton_edit_student_clicked()
{
    // Pre-fill the form fields with the existing student data
    ui->lineEdit_student_name->setText(QString::fromStdString(currentStudent.getName()));
    ui->lineEdit_student_major->setText(QString::fromStdString(currentStudent.getMajor()));
    ui->lineEdit_student_interest->setText(QString::fromStdString(currentStudent.getInterest()));
    ui->lineEdit_student_goal->setText(QString::fromStdString(currentStudent.getCareerGoal()));
    ui->lineEdit_student_school->setText(QString::fromStdString(currentStudent.getTargetTransferCollege()));

    // Switch back to the login page
    ui->stackedWidget->setCurrentWidget(ui->page_student_login);
}

void MainWindow::on_pushButton_back_dashboard_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}

void MainWindow::on_pushButton_back_match_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_student_dashboard);
}

bool MainWindow::containsIgnoreCase(const std::string& haystack, const std::string& needle)
{
    if (needle.empty()) return false;

    std::string h = haystack;
    std::string n = needle;
    std::transform(h.begin(), h.end(), h.begin(), ::tolower);
    std::transform(n.begin(), n.end(), n.begin(), ::tolower);

    return h.find(n) != std::string::npos;
}

int MainWindow::computeMatchScore(const Alumni& alumni)
{
    int score = 0;

    // +3 if same major
    if (containsIgnoreCase(alumni.getMajor(), currentStudent.getMajor()) ||
        containsIgnoreCase(currentStudent.getMajor(), alumni.getMajor())) {
        score += 3;
    }

    // +2 if student's interest matches alumni's major or job title
    if (containsIgnoreCase(alumni.getMajor(), currentStudent.getInterest()) ||
        containsIgnoreCase(alumni.getJobTitle(), currentStudent.getInterest())) {
        score += 2;
    }

    // +2 if same school (student's target == alumni's school)
    if (containsIgnoreCase(alumni.getAlumniSchool(), currentStudent.getTargetTransferCollege()) ||
        containsIgnoreCase(currentStudent.getTargetTransferCollege(), alumni.getAlumniSchool())) {
        score += 2;
    }

    // +1 if career goal mentioned in description or job title
    if (containsIgnoreCase(alumni.getDescription(), currentStudent.getCareerGoal()) ||
        containsIgnoreCase(alumni.getJobTitle(), currentStudent.getCareerGoal())) {
        score += 1;
    }

    return score;
}

void MainWindow::on_pushButton_alumni_login_clicked()
{
    // Clear any previously-entered values so the form starts fresh
    ui->lineEdit_alumni_name->clear();
    ui->lineEdit_alumni_major->clear();
    ui->lineEdit_alumni_company->clear();
    ui->lineEdit_alumni_job->clear();
    ui->lineEdit_alumni_school->clear();
    ui->lineEdit_alumni_description->clear();

    ui->stackedWidget->setCurrentWidget(ui->page_alumni_login);
}

void MainWindow::on_pushButton_back_from_alumni_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}

void MainWindow::on_pushButton_alumni_submit_clicked()
{
    // Read all 6 fields from the form
    string name        = trimmed(ui->lineEdit_alumni_name->text().toStdString());
    string major       = trimmed(ui->lineEdit_alumni_major->text().toStdString());
    string company     = trimmed(ui->lineEdit_alumni_company->text().toStdString());
    string jobTitle    = trimmed(ui->lineEdit_alumni_job->text().toStdString());
    string description = trimmed(ui->lineEdit_alumni_description->text().toStdString());
    string school      = trimmed(ui->lineEdit_alumni_school->text().toStdString());

    // Input validation: name and major are required
    if (name.empty() || major.empty()) {
        QMessageBox::warning(this, "Missing Information",
                             "Please enter at least your name and major.");
        return;
    }

    // Reject the pipe character — it would corrupt the file format
    auto containsPipe = [](const std::string& s) {
        return s.find('|') != std::string::npos;
    };
    if (containsPipe(name) || containsPipe(major) || containsPipe(company) ||
        containsPipe(jobTitle) || containsPipe(description) || containsPipe(school)) {
        QMessageBox::warning(this, "Invalid Character",
                             "The '|' character is not allowed in any field. Please remove it.");
        return;
    }

    // Build the Alumni object
    Alumni a(name, major, company, jobTitle, description, school);

    if (currentAlumnusIndex == -1) {
        // First submission: append to list, remember the index
        alumniList.push_back(a);
        currentAlumnusIndex = (int)alumniList.size() - 1;
    } else {
        // Re-submission (after Edit): overwrite the existing entry in place
        alumniList[currentAlumnusIndex] = a;
    }


    // Keep a copy on the side so Edit Info can pre-fill the form
    currentAlumnus = a;

    // Persist to disk. If save fails, warn the user but don't block them —
    // their data is still in memory and will appear in the alumni list.
    try {
        saveAlumniToFile();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Save Error",
                              QString("Could not save alumni data to disk:\n%1\n\n"
                                      "Your changes are kept in memory for this session "
                                      "but will be lost when you close the app.").arg(e.what()));
    }

    // Build a short welcome message for the dashboard
    QString welcome = "Welcome, " +
                      QString::fromStdString(currentAlumnus.getName()) +
                      "! You're listed as " +
                      QString::fromStdString(currentAlumnus.getJobTitle()) +
                      " at " +
                      QString::fromStdString(currentAlumnus.getCompany()) +
                      ".";
    ui->label_alumni_dashboard_welcome->setText(welcome);

    // Go to the dashboard
    ui->stackedWidget->setCurrentWidget(ui->page_alumni_dashboard);
}

void MainWindow::on_pushButton_back_alumni_dashboard_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}

void MainWindow::on_pushButton_edit_alumni_clicked()
{
    // Pre-fill the alumni login form with the current alumnus's data
    ui->lineEdit_alumni_name->setText(QString::fromStdString(currentAlumnus.getName()));
    ui->lineEdit_alumni_major->setText(QString::fromStdString(currentAlumnus.getMajor()));
    ui->lineEdit_alumni_company->setText(QString::fromStdString(currentAlumnus.getCompany()));
    ui->lineEdit_alumni_job->setText(QString::fromStdString(currentAlumnus.getJobTitle()));
    ui->lineEdit_alumni_school->setText(QString::fromStdString(currentAlumnus.getAlumniSchool()));
    ui->lineEdit_alumni_description->setText(QString::fromStdString(currentAlumnus.getDescription()));

    // Navigate directly to the form page (do NOT route through the login button,
    // which clears all fields on entry)
    ui->stackedWidget->setCurrentWidget(ui->page_alumni_login);
}

// ---------------------------------------------------------------------------
// File I/O: persist alumni data to disk so it survives across runs.
// File location: alumni.txt next to the executable (applicationDirPath).
// Format: one alumnus per line, fields pipe-delimited:
//     name|major|company|jobTitle|description|alumniSchool
// ---------------------------------------------------------------------------

void MainWindow::saveAlumniToFile()
{
    const QString path = QCoreApplication::applicationDirPath() + "/alumni.txt";
    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        throw std::runtime_error(
            ("Could not open file for writing: " + path).toStdString());
    }

    QTextStream out(&file);
    for (const Alumni& a : alumniList) {
        out << QString::fromStdString(a.getName())          << "|"
            << QString::fromStdString(a.getMajor())         << "|"
            << QString::fromStdString(a.getCompany())       << "|"
            << QString::fromStdString(a.getJobTitle())      << "|"
            << QString::fromStdString(a.getDescription())   << "|"
            << QString::fromStdString(a.getAlumniSchool())  << "\n";
    }

    file.close();
}

void MainWindow::loadAlumniFromFile()
{
    const QString path = QCoreApplication::applicationDirPath() + "/alumni.txt";
    QFile file(path);

    // Missing file is not an error — it just means no saved data yet.
    // Caller (constructor) will fall back to seed data.
    if (!file.exists()) {
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error(
            ("Could not open file for reading: " + path).toStdString());
    }

    QTextStream in(&file);
    int lineNumber = 0;
    while (!in.atEnd()) {
        const QString line = in.readLine();
        ++lineNumber;

        // Skip blank lines silently.
        if (line.trimmed().isEmpty()) {
            continue;
        }

        const QStringList fields = line.split('|');
        if (fields.size() != 6) {
            throw std::runtime_error(
                ("Malformed line " + QString::number(lineNumber) +
                 " in " + path + ": expected 6 fields, got " +
                 QString::number(fields.size())).toStdString());
        }

        alumniList.push_back(Alumni(
            fields[0].toStdString(),
            fields[1].toStdString(),
            fields[2].toStdString(),
            fields[3].toStdString(),
            fields[4].toStdString(),
            fields[5].toStdString()
            ));
    }

    file.close();
}

void MainWindow::on_pushButton_continue_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->page_home);
}


