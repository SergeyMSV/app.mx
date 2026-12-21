'use strict';

const sc_config = require('./config.js');
const sc_utils = require('./utils.js')

exports.GetPage = function () {
    const idStr = "mqtt";
    return `<tr><td id="color${idStr}" bgcolor="white"></td><td>MQTT</td><td id="input${idStr}_last_conn_tm"></td></tr>`;
}

exports.GetPageData = function () {
    // data - input_last_conn_tm = "2026-12-21 19:47:47"
    //      |       - ...
    //      |
    //      - color = "green"
    let data = { };
    const mxmqtt = GetMxMqtt();
    if (mxmqtt.mqtt === undefined)
        return data;
    data.input_last_conn_tm = mxmqtt.mqtt.time;
    data.color = mxmqtt.mqtt.status == 'ok' ? 'green' : 'red';
    return data;
}

function GetMxMqtt() {
    const configOut = sc_config.GetConfig().out;
    const fileLatest = sc_utils.GetOutFile(configOut.path, "mxmqtt");
    if (fileLatest === undefined || !fileLatest.length)
        return {};
    const fileNameParsed = sc_utils.ParseFileName(fileLatest);
    if (fileNameParsed === undefined)
        return {};
    let data = {};
    const filePath = configOut.path + '/' + fileLatest;
    try {
        data.mqtt = sc_utils.ReadFileJSON(filePath);
    } catch (err) {
        data = {};
    }
    data.utc_file = fileNameParsed.dateTime;
    return data;
}
