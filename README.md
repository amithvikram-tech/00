# B24CS306L data structures lab

[Read all seven questions, solutions and sample runs](Questions.md)

Use one source file at a time. The C and CPP folders contain identical programs. In 06 each insertion takes the first character of one token. In 07 and 08 enter one field per line. In 09 and 10 the extra question files cover the data in the problem statements.

## Interactive examples

Each transcript includes the keys entered at the prompts. The .in files are for replay and the .out files are for comparing redirected output.

| Program | Console transcript |
| --- | --- |
| 06 | [Circular queue](Samples/06.txt) |
| 07 | [Student list and stack](Samples/07.txt) |
| 08 | [Employee list and deque](Samples/08.txt) |
| 09 | [Screenshot example](Samples/09.txt) · [Question polynomial](Samples/09-question.txt) |
| 10 | [Screenshot example](Samples/10.txt) · [All twelve keys](Samples/10-question.txt) |
| 11 | [Directed graph](Samples/11.txt) |
| 12 | [Hash table](Samples/12.txt) |

The manual shows partial runs. The examples join those operations and include menu exits. Phone numbers keep leading zeros. Salaries retain their entered values. Program 09 prints 13061250 for the screenshot polynomial at (3,3,5) because the manual's 19586 is the result of 16-bit overflow.

## Download in Windows Command Prompt

Run in a fresh folder. Keep the spaces around -fLO.

```bat
curl.exe -fLO https://github.com/amithvikram-tech/00/archive/main.zip
tar -xf main.zip
cd 00-main
start CPP
```

## Download everything with Windows PowerShell

```powershell
curl.exe -fL https://github.com/amithvikram-tech/00/archive/main.zip -o DSA.zip
Expand-Archive .\DSA.zip -DestinationPath .\DSA
explorer.exe .\DSA\00-main\CPP
```

## Download one exercise with Windows PowerShell

Run these commands in a new, empty practice folder.

```powershell
$base = "https://raw.githubusercontent.com/amithvikram-tech/00/main"
curl.exe -I "$base/CPP/06.cpp"
curl.exe -fL "$base/CPP/06.cpp" -o 06.cpp
curl.exe -fL "$base/Samples/06.in" -o 06.in
curl.exe -fL "$base/Samples/06.out" -o 06.out
Get-Content .\06.cpp
```

-I requests headers. -f fails on HTTP errors, -L follows redirects and -o sets the output file. Existing files of the same name will be overwritten.

Open 06.cpp in Dev-C++ and choose Compile & Run. If g++ is on your PATH, you can also test from PowerShell.

```powershell
g++ -std=c++98 06.cpp -o queue.exe
Get-Content .\06.in | .\queue.exe
Get-Content .\06.out
```

## Practice offline

With Python installed, open PowerShell in the extracted repository folder.

```powershell
py -m http.server 8000 --bind 127.0.0.1
```

In a second PowerShell window, use a new practice folder. Set the following variable and run the download commands above, skipping the first assignment.

```powershell
$base = "http://127.0.0.1:8000"
curl.exe -fL "$base/CPP/06.cpp" -o 06.cpp
```

Press Ctrl+C in the server window to stop it.

