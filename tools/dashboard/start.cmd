@echo off
rem DQV decomp dashboard: starts the server and opens the page
start "" http://127.0.0.1:8765
python "%~dp0server.py" %*
