#include "fileio.h"

FileIO::FileIO(QObject *parent) : QObject(parent) {}

QUrl FileIO::source() const { return m_source; }

void FileIO::setSource(const QUrl &url) {
    if (m_source == url) return;
    m_source = url;
    emit sourceChanged();
}

QString FileIO::text() const { return m_text; }

void FileIO::setText(const QString &t) {
    if (m_text == t) return;
    m_text = t;
    emit textChanged();
}

//ДОПОМІЖНА ФУНКЦІЯ ДЛЯ ОТРИМАННЯ ШЛЯХУ
QString getPath(const QUrl &url) {
    if (url.isLocalFile()) {
        return url.toLocalFile();
    }
    return url.toString();
}

bool FileIO::read() {
    QString path = getPath(m_source);

    if (path.isEmpty()) {
        emit errorOccurred("Шлях до файлу порожній");
        return false;
    }

    QFile file(path);
    if (!file.exists()) {
        emit errorOccurred("Файл ще не створено (спочатку збережіть дані)");
        return false;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        emit errorOccurred("Не вдалося відкрити файл для читання");
        return false;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    setText(in.readAll());
    return true;
}

bool FileIO::write() {
    QString path = getPath(m_source);

    if (path.isEmpty()) {
        emit errorOccurred("Шлях до файлу порожній");
        return false;
    }

    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit errorOccurred("Не вдалося відкрити файл для запису (перевірте права доступу)");
        return false;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << m_text;
    return true;
}
