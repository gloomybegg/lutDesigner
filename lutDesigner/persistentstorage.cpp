#include "persistentstorage.h"
#include <QStandardPaths>
#include <QFileInfo>
#include <fstream>
#include <iostream>
#include <string>

PersistentStorage::PersistentStorage()
{
    QString home = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);

    loadLUTfolder = home;
    saveLUTfolder = home;
    loadImageFolder = home;
    loadPrePostLUTfolder = home;
    exportCubeFolder = home;

    storageFilename = ".lutTrainStorage.txt";
}

void PersistentStorage::setLoadLUTfolderFromFullPath(QString &string) {
    QFileInfo info(string);
    loadLUTfolder = info.dir();
}

void PersistentStorage::setSaveLUTfolderFromFullPath(QString &string) {
    QFileInfo info(string);
    saveLUTfolder = info.dir();
}

void PersistentStorage::setLoadImageFolderFromFullPath(QString &string) {
    QFileInfo info(string);
    loadImageFolder = info.dir();
}

void PersistentStorage::setLoadPrePostFolderFromFullPath(QString &string) {
    QFileInfo info(string);
    loadPrePostLUTfolder = info.dir();
}

void PersistentStorage::setExportCubeFolderFromFullPath(QString &string) {
    QFileInfo info(string);
    exportCubeFolder = info.dir();
}

QString PersistentStorage::getLoadLUTfolderFromFullPath() {
    return loadLUTfolder.path();
}

QString PersistentStorage::getSaveLUTfolderFromFullPath() {
    return saveLUTfolder.path();
}

QString PersistentStorage::getLoadImageFolderFromFullPath() {
    return loadImageFolder.path();
}

QString PersistentStorage::getLoadPrePostFolderFromFullPath() {
    return loadPrePostLUTfolder.path();
}

QString PersistentStorage::getExportCubeFolderFromFullPath() {
    return exportCubeFolder.path();
}


void PersistentStorage::save() {
    QString storagePath = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + QDir::separator() + storageFilename;

    std::ofstream storage(storagePath.toStdString().c_str());

    if (!storage.is_open())
        return;

    storage << "loadLUTfolder " << loadLUTfolder.absolutePath().toStdString() + "\n";
    storage << "saveLUTfolder " << saveLUTfolder.absolutePath().toStdString() + "\n";
    storage << "loadImageFolder " << loadImageFolder.absolutePath().toStdString() + "\n";
    storage << "loadPrePostLUTfolder " << loadPrePostLUTfolder.absolutePath().toStdString() + "\n";
    storage << "exportCubeFolder " << exportCubeFolder.absolutePath().toStdString() + "\n";

    storage.close();
}

void PersistentStorage::load() {
    QString storagePath = QStandardPaths::writableLocation(QStandardPaths::HomeLocation) + QDir::separator() + storageFilename;

    std::ifstream storage(storagePath.toStdString().c_str());

    if (!storage.is_open())
        return;

    std::string keyword, word;

    storage >> keyword >> word;
    if (keyword != "loadLUTfolder")
        return;
    loadLUTfolder.setPath(QString::fromStdString(word));

    storage >> keyword >> word;
    if (keyword != "saveLUTfolder")
        return;
    saveLUTfolder.setPath(QString::fromStdString(word));

    storage >> keyword >> word;
    if (keyword != "loadImageFolder")
        return;
    loadImageFolder.setPath(QString::fromStdString(word));

    storage >> keyword >> word;
    if (keyword != "loadPrePostLUTfolder")
        return;
    loadPrePostLUTfolder.setPath(QString::fromStdString(word));

    storage >> keyword >> word;
    if (keyword != "exportCubeFolder")
        return;
    exportCubeFolder.setPath(QString::fromStdString(word));

    storage.close();
}
