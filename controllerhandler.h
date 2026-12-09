#ifndef CONTROLLERHANDLER_H
#define CONTROLLERHANDLER_H

#include <QObject>
#ifndef  Q_OS_ANDROID
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#endif
#include <QTimer>

class controllerhandler: public QObject
{
    Q_OBJECT
    Q_PROPERTY(int horizontalAxis READ horizontalAxis NOTIFY axisChanged)
    Q_PROPERTY(int verticalAxis READ verticalAxis NOTIFY axisChanged)
private:
    int m_horizontalAxis{};
    int m_verticalAxis{};
    int m_confighorizon{0};
    int m_configvertical{1};
#ifndef Q_OS_ANDROID
    SDL_Gamepad *m_gamepad = nullptr;
    SDL_Joystick *m_joystick = nullptr;
#endif
    QTimer *timer =  nullptr;
public:
    void readjson();
    int horizontalAxis();
    int verticalAxis();
    controllerhandler(QObject *parent = nullptr);
    ~controllerhandler();
signals:
    void axisChanged();
private slots:
    void joystick();
};

#endif // CONTROLLERHANDLER_H
