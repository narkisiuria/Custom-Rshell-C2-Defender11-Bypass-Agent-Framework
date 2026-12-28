@echo off

REM require commit message
if "%~1"=="" (
    echo Usage: %~nx0 "commit message"
    exit /b 1
)

git add .
git commit -m "%~1"

REM push; if it fails (remote ahead), pull then push
git push
if errorlevel 1 (
    echo encountered merge conflict. pulling...
    git pull --no-rebase
    git push
)

echo done.