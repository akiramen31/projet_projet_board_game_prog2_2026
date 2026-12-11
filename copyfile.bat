@echo off
REM #!AutoCopy
xcopy /s /y /i "%~dp0Assets" "%~dp0ProjetBoardGame\Debug\Assets"
xcopy /s /y /i "%~dp0Assets" "%~dp0ProjetBoardGame\Release\Assets"
xcopy /s /y /i "%~dp0Assets" "%~dp0ProjetBoardGame\Projet_SFML\Assets"
