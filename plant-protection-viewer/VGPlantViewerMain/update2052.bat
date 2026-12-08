lupdate %~dp0 %~dp0../base %~dp0../../common-librarys -ts %~dp0VigaApp.ts
xml2ts -f %~dp0/UavParameterLimits.xml -ts %~dp0/xml.ts -c -tr name/desc/unit/group
pause