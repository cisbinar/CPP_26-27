g++ -std=c++20 -Wall -Wextra main.cpp ExprTree.cpp Parser.cpp Dump.cpp -lm -o diff_app.exe
if ($LASTEXITCODE -eq 0) {
    .\diff_app.exe
}