#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QDebug>
#include "loginwindow.h"
#include "mainwindow.h"
#include "moviedatabase.h"

// Helper: find movies.csv in several likely locations relative to the executable.
static QString findMoviesCsv()
{
    QString appDir = QCoreApplication::applicationDirPath();
    QStringList candidates;

    // 1) build-folder/data/movies.csv
    candidates << QDir(appDir).filePath("data/movies.csv");
    // 2) build-folder/../data/movies.csv (data next to project dir)
    candidates << QDir(appDir).filePath("../data/movies.csv");
    // 3) build-folder/../../data/movies.csv (one more level up just in case)
    candidates << QDir(appDir).filePath("../../data/movies.csv");

    for (const QString &path : candidates) {
        if (QFile::exists(path)) {
            return path;
        }
    }
    // default: first candidate (for error message)
    return candidates.value(0);
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MovieDatabase db;

    QString moviesPath = findMoviesCsv();
    if (!db.loadMovies(moviesPath)) {
        QMessageBox::critical(nullptr,
                              "Movie Recommender",
                              "Could not load movies.csv.\n"
                              "Tried path: " + moviesPath +
                              "\n\nPlease copy the 'data' folder next to the executable "
                              "or inside the build folder as explained in README.txt.");
    }

    // Users are stored in a file next to the executable in a data/ subfolder.
    QString usersPath = QDir(QCoreApplication::applicationDirPath())
                        .filePath("data/users.txt");
    db.loadUsers(usersPath);

    LoginWindow login(&db);
    MainWindow *mainWin = nullptr;

    QObject::connect(&login, &LoginWindow::loginSuccess,
                     [&](const User &user) {
                         mainWin = new MainWindow(user, &db);
                     });

    int dialogResult = login.exec();
    if (dialogResult == QDialog::Accepted && mainWin) {
        mainWin->show();
        int result = app.exec();
        db.saveUsers(usersPath);
        return result;
    }

    // If login cancelled
    db.saveUsers(usersPath);
    return 0;
}
