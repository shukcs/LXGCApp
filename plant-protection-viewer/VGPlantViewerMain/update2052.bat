lupdate %~dp0 %~dp0../base %~dp0../protocol %~dp0../../common-librarys -ts %~dp0VigaApp.ts
xml2ts -f %~dp0UavParameterLimits.xml -ts %~dp0xml.ts -c -tr name/desc/unit/group
pause