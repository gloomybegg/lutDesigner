#ifndef PERSISTENTSTORAGE_H
#define PERSISTENTSTORAGE_H

#include <QString>
#include <QDir>

class PersistentStorage
{
public:
    PersistentStorage();

    QString storageFilename;

    QDir loadLUTfolder;
    QDir saveLUTfolder;
    QDir loadImageFolder;
    QDir loadPrePostLUTfolder;
    QDir exportCubeFolder;

    void setLoadLUTfolderFromFullPath(QString &string);
    void setSaveLUTfolderFromFullPath(QString &string);
    void setLoadImageFolderFromFullPath(QString &string);
    void setLoadPrePostFolderFromFullPath(QString &string);
    void setExportCubeFolderFromFullPath(QString &string);
    QString getLoadLUTfolderFromFullPath();
    QString getSaveLUTfolderFromFullPath();
    QString getLoadImageFolderFromFullPath();
    QString getLoadPrePostFolderFromFullPath();
    QString getExportCubeFolderFromFullPath();

    void save();
    void load();
};

#endif // PERSISTENTSTORAGE_H
