import QtQuick
import QtQuick.Layouts
import QtQuick.Controls.Basic
import ControllerHandler
import QtLocation
import QtPositioning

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

    Plugin{
        id: osmPlugin
        name: "osm"
        PluginParameter{name: "osm.useragent"; value: "ControllerHandlerApp"}
        PluginParameter { name: "osm.mapping.providersrepository.disabled"; value: true }
    }

    Map{
        id: map
        anchors.fill: parent
        plugin: osmPlugin
        center: QtPositioning.coordinate(40.4093, 49.8671)
        zoomLevel: 13

        MapQuickItem{
            coordinate: map.center
            anchorPoint.x: marker.width / 2
            anchorPoint.y: marker.height / 2
            sourceItem: Rectangle{
                id: marker
                width: 20; height:20; radius:10
                color: "#00adb5"; border.color: "white"; border.width: 2

            }
        }
    }

    Timer{
        interval: 16
        running: true
        repeat:true
        onTriggered: {
            var dx = myHandler.horizontalAxis
            var dy = myHandler.verticalAxis
            if(Math.abs(dx) < 20) dx = 0
            if(Math.abs(dy) < 20) dy = 0
            if(dx !== 0 || dy !== 0 ) {
                var speed = 0.03
                map.pan(dx * speed, dy * speed)
            }

        }
    }

}
