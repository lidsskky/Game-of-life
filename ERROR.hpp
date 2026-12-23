#pragma once
#include <exception>

class Exception : public std::exception {
public:
    virtual const char* err() const { return "Ошибка игры"; }
    const char* what() const noexcept override { return err(); }
    virtual ~Exception() = default;
};

class IndexOutOfRange : public Exception {
public:
    const char* err() const override { return "Такой клетки или такого игрока нет"; }
};

class FileError : public Exception {
public:
    const char* err() const override { return "Не найден Road.json. Проверьте папку запуска."; }
};

class SettingsError : public Exception {
public:
    const char* err() const override { return "Проверьте Road.json, цвета RGB и размер колеса (5 или 10)."; }
};

class FontError : public Exception {
public:
    const char* err() const override { return "Не удалось открыть шрифт из Road.json"; }
};
