#include "controllerhandler.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

// ---------------- Android: Java-dan gələn ox dəyərləri ----------------
#ifdef Q_OS_ANDROID
#include <jni.h>
#include <atomic>

static std::atomic<float> g_axisX{0.f};
static std::atomic<float> g_axisY{0.f};

static void nativeAxis(JNIEnv *, jclass, jfloat x, jfloat y)
{
    g_axisX = x;
    g_axisY = y;
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *)
{
    JNIEnv *env;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK)
        return JNI_ERR;
    jclass cls = env->FindClass("com/example/controller/MyActivity");
    if (!cls)
        return JNI_ERR;
    static const JNINativeMethod methods[] = {
        {"nativeAxis", "(FF)V", reinterpret_cast<void *>(nativeAxis)}
    };
    env->RegisterNatives(cls, methods, 1);
    return JNI_VERSION_1_6;
}
#endif
// -----------------------------------------------------------------------

void controllerhandler::readjson()
{
#ifdef Q_OS_ANDROID
    QString filePath = ":/config.json";   // Qt resursu (aşağıdakı qeydə bax)
#else
    QString filePath = "C:/Users/ASUS/Documents/ControllerHandler/config.json";
#endif
    QFile File(filePath);
    if (File.open(QIODevice::ReadOnly)) {
        QByteArray Bytes = File.readAll();
        File.close();
        QJsonDocument Document = QJsonDocument::fromJson(Bytes);
        QJsonObject jsonObj = Document.object();
        QJsonObject axes = jsonObj["axes_mapping"].toObject();
        m_confighorizon = axes["horizontal_axis"].toInt();
        m_configvertical = axes["vertical_axis"].toInt();
    } else {
        qDebug() << "config.json acilmadi:" << filePath;
    }
}

void controllerhandler::joystick()
{
    int newX = m_horizontalAxis;
    int newY = m_verticalAxis;

#ifdef Q_OS_ANDROID
    newX = int(g_axisX * 32767) / 100;
    newY = int(g_axisY * 32767) / 100;
#else
    SDL_UpdateGamepads();
    SDL_UpdateJoysticks();

    if (m_gamepad) {
        SDL_GamepadAxis axisX = static_cast<SDL_GamepadAxis>(m_confighorizon);
        SDL_GamepadAxis axisY = static_cast<SDL_GamepadAxis>(m_configvertical);
        newX = SDL_GetGamepadAxis(m_gamepad, axisX) / 100;
        newY = SDL_GetGamepadAxis(m_gamepad, axisY) / 100;
    } else if (m_joystick) {
        newX = SDL_GetJoystickAxis(m_joystick, m_confighorizon) / 100;
        newY = SDL_GetJoystickAxis(m_joystick, m_configvertical) / 100;
    }
#endif

    if (newX != m_horizontalAxis || newY != m_verticalAxis) {
        m_horizontalAxis = newX;
        m_verticalAxis = newY;
        emit axisChanged();
    }
}

int controllerhandler::horizontalAxis()
{
    return m_horizontalAxis;
}

int controllerhandler::verticalAxis()
{
    return m_verticalAxis;
}

controllerhandler::controllerhandler(QObject *parent)
    : QObject(parent)
{
    readjson();

#ifndef Q_OS_ANDROID
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");

    if (!SDL_Init(SDL_INIT_GAMEPAD | SDL_INIT_JOYSTICK)) {
        qDebug() << "SDL3 init error:" << SDL_GetError();
    }

    int numJoysticks = 0;
    SDL_JoystickID *joystickIDs = SDL_GetJoysticks(&numJoysticks);

    if (numJoysticks > 0 && joystickIDs) {
        if (SDL_IsGamepad(joystickIDs[0])) {
            m_gamepad = SDL_OpenGamepad(joystickIDs[0]);
            if (m_gamepad) {
                qDebug() << "Gamepad qosuldu:" << SDL_GetGamepadName(m_gamepad);
            }
        }

        if (!m_gamepad) {
            m_joystick = SDL_OpenJoystick(joystickIDs[0]);
            if (m_joystick) {
                qDebug() << "Joystick qosuldu:" << SDL_GetJoystickName(m_joystick);
            }
        }
        SDL_free(joystickIDs);
    } else {
        qDebug() << "Hec bir cihaz tapilmadi.";
    }
#endif

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &controllerhandler::joystick);
    timer->start(16);
}

controllerhandler::~controllerhandler()
{
#ifndef Q_OS_ANDROID
    if (m_gamepad)  SDL_CloseGamepad(m_gamepad);
    if (m_joystick) SDL_CloseJoystick(m_joystick);
    SDL_Quit();
#endif
}