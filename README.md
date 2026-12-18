# DSA curl practice

Each program is standalone. Use one source file at a time in Dev-C++.
The C and CPP directories contain the same code with different extensions.

## Download everything with Windows PowerShell

```powershell
curl.exe -fL https://github.com/amithvikram-tech/00/archive/refs/heads/main.zip -o DSA.zip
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

## Programs

| File | Exercise | Input |
| --- | --- | --- |
| 06 | Circular queue | Choose 1, enter qwaszx, then 3. The first five fit. The program reports overflow for x. |
| 07 | Student singly linked list | Build at the front. Enter USN, name, branch, semester and phone. |
| 08 | Employee doubly linked list | Build at the rear. Enter SSN, name, department, job, salary and phone. |
| 09 | Circular polynomial lists | Enter x y z, then each term count and rows of coefficient and three exponents. |
| 10 | Binary search tree | Choose 1, enter N and N integers. Equal keys go right. |
| 11 | Directed graph | Enter N, the N by N binary matrix and start city from 1 to N. |
| 12 | Linear probing | Enter table size 1 to 100. Use four-digit positive IDs and names. |

See Samples for full examples. Use underscores for spaces in text fields.
Use names up to 31 characters, jobs up to 23 and other text fields up to 15.
