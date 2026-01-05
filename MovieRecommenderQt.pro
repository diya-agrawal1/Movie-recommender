QT       += widgets

CONFIG   += c++17
CONFIG   -= app_bundle

TARGET = MovieRecommenderQt
TEMPLATE = app

SOURCES +=         main.cpp         loginwindow.cpp         signupdialog.cpp         mainwindow.cpp         moviedatabase.cpp         recommender.cpp

HEADERS +=         loginwindow.h         signupdialog.h         mainwindow.h         movie.h         user.h         moviedatabase.h         recommender.h
