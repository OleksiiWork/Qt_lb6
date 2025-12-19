#ifndef FILEIO_H
#define FILEIO_H

#include <QObject>
#include <QUrl>
#include <QFile>
#include <QTextStream>

class FileIO : public QObject {
    Q_OBJECT
    Q_PROPERTY(QUrl source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)

public:
    explicit FileIO(QObject *parent = nullptr);

    QUrl source() const;
    void setSource(const QUrl &url);

    QString text() const;
    void setText(const QString &t);

    Q_INVOKABLE bool read();
    Q_INVOKABLE bool write();

signals:
    void sourceChanged();
    void textChanged();
    void errorOccurred(const QString &message);

private:
    QUrl m_source;
    QString m_text;
};

#endif // FILEIO_H
