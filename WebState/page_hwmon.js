'use strict';

const sc_config = require('./config.js'); // for mxdssens
const sc_utils = require('./utils.js');

exports.GetPage = function () {
    let str = '';
    for (const i of g_hwmon)
        str += `<tr><td id="color${i.id ?? ''}"></td><td>${i.name ?? ''}</td><td id="input${i.id ?? ''}"></td></tr>`; // '...-input' contains Temperature and Humidity at the same time.
    const mxdssens = GetMxDSSens();
    if (mxdssens.sens === undefined)
        return str;
    for (const i of mxdssens.sens)
        str += `<tr><td id="color${i.id ?? ''}"></td><td>${i.name ?? ''} ${i.label ?? ''}</td><td id="input${i.id ?? ''}"></td></tr>`; // '...-input' contains Temperature and Humidity at the same time.
    return str;
}

exports.GetPageData = function () {
    // data - input - hwmon0 = "T: 21.35°C H: 65.43%"
    //      |       - hwmon1 = "T:121.35°C H:100.00%"
    //      |       - hwmon2 = "T:-21.35°C H:100.00%"
    //      |       - hwmon3 = "T: -2.35°C H:  2.34%"
    //      |       - ...
    //      |
    //      - color - hwmon0 = "green"
    //              - hwmon1 = "yellow"
    //              - ...
    let data = { input: {}, color: {} };
    for (let i of g_hwmon) {
        if (Object.hasOwn(i, 'temp1_input')) {
            const temp = ReadHwmon(i.dir + '/' + 'temp1_input', 1000); // [#] 1000
            data['input'][i.id] = FormatTemperatureString(temp);
            data['color'][i.id] = FormatTemperatureColor(temp);
        }
        if (Object.hasOwn(i, 'humidity1_input')) {
            const humid = ReadHwmon(i.dir + '/' + 'humidity1_input', 1000); // [#] 1000
            data['input'][i.id] += ' ' + FormatHumidityString(humid);
        }
    }

    const mxdssens = GetMxDSSens();
    if (mxdssens.sens === undefined)
        return data;
    for (let i of mxdssens.sens) {
        if (Object.hasOwn(i, 'temp1_input')) {
            const temp = parseFloat(i['temp1_input']);
            data['input'][i.id] = FormatTemperatureString(temp);
            data['color'][i.id] = FormatTemperatureColor(temp);
        }
    }

    return data;
}

let g_hwmon = (() => {
    try {
        let data = [];
        const dir = '/sys/class/hwmon';
        const dirsHwmon = sc_utils.ReadDir(dir);
        let dataIndex = 0;
        for (const dh of dirsHwmon) {
            if (dh.includes('hwmon', 0)) {
                data[dataIndex] = {};
                data[dataIndex].id = dh;
                const dirHwmonX = dir + '/' + dh;
                data[dataIndex].dir = dirHwmonX;
                const filesHwmonX = sc_utils.ReadDir(dirHwmonX + '/'); // It's a link. For "ls -la" last slash is needed in order to show files in the directory.
                for (const fh of filesHwmonX) {
                    if (fh == 'name' || fh == 'label' || fh == 'temp1_input' || fh == 'humidity1_input')
                        data[dataIndex][fh] = sc_utils.ReadFile(dirHwmonX + '/' + fh);
                    else if (fh == 'of_node') {
                        const regStr = sc_utils.ReadFile(dirHwmonX + '/' + fh + '/reg');
                        data[dataIndex].reg = regStr ? regStr.charCodeAt(0) : 0;
                    }
                }
                ++dataIndex;
            }
        }
        return data;
    }
    catch (err) {
        console.error(err); // It can be written only once when the device is started.
    }
    return [];
})();

function FormatTemperatureString(a_value) {
    if (isNaN(a_value))
        return 'n/a';
    let val = (a_value).toFixed(2);
    val = val.padStart(6, ' ');
    return 'T:' + val + '\xB0C'; // 0xB0 - Celsius degree sign.
}

function FormatTemperatureColor(a_value) {
    if (isNaN(a_value))
        return 'red';
    if (a_value < 0)
        return 'blue';
    if (a_value > 50)
        return 'yellow';
    return 'green';
}

function FormatHumidityString(a_value) {
    if (isNaN(a_value))
        return 'n/a';
    let val = (a_value).toFixed(2);
    val = val.padStart(6, ' ');
    return 'H:' + val + '%';
}

function ReadHwmon(a_path, a_div) {
    try {
        const str = sc_utils.ReadFile(a_path, '');
        const num = parseInt(str);
        if (isNaN(num))
            return 'n/a';
        return num / a_div;
    }
    catch {
        return 'err';
    }
}

function GetMxDSSens() {
    const configOut = sc_config.GetConfig().out;
    const fileLatest = sc_utils.GetOutFile(configOut.path, "mxdssens");
    if (fileLatest === undefined || !fileLatest.length)
        return {};
    const fileNameParsed = sc_utils.ParseFileName(fileLatest);
    if (fileNameParsed === undefined)
        return {};
    let data = {};
    const filePath = configOut.path + '/' + fileLatest;
    try {
        data.sens = sc_utils.ReadFileJSON(filePath);
    } catch (err) {
        data = {};
    }
    data.utc_file = fileNameParsed.dateTime;
    return data;
}
