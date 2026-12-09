import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import ControllerHandler

Window {
    id: window
    width: 640
    height: 480
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("Hello World")

    ControllerHandler{
        id: myHandler
    }

    Rectangle{
        anchors.fill: parent
        color:"#1e1e1e"


        Rectangle{
            id: movingSquare
            width: 60
            height: 60
            color: "#00adb5"
            radius: 10

            x: (parent.width /2) + myHandler.horizontalAxis
            y: (parent.height /2) + myHandler.verticalAxis

            Behavior on x{NumberAnimation{duration:30}}
            Behavior on y{NumberAnimation{duration:30}}
        }
    }
}
