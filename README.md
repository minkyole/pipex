# pipex
Pipex Summary: This project is the discovery in detail and by programming of a UNIX mechanism that you already know. 요약: 이 프로젝트에서는 여러분이 이미 알고 계신 UNIX 동작 원리를 프로그래밍을 통해 상세히 파헤쳐볼 것입니다.

Objectives
Your objective is to code the Pipex program.
여러분의 목표는 Pipex 프로그램을 작성하는 것입니다.

It should be executed in this way:
프로그램은 다음과 같이 실행될 것입니다:

$> ./pipex file1 cmd1 cmd2 file2
Just in case: file1 and file2 are file names, cmd1 and cmd2 are shell commands with their parameters.
설명해 드리자면: file1과 file2는 파일명이고, cmd1과 cmd2에는 쉘 명령어와 그에 대한 인자값이 들어갑니다.

The execution of the pipex program should do the same as the next shell command:
pipex 프로그램의 동작 결과는 다음 명령줄을 쉘에서 실행할 때의 결과와 동일하여야 합니다.

$> < file1 cmd1 | cmd2 > file2
Chapter 3.1 Examples
$> ./pipex infile ``ls -l'' ``wc -l'' outfile
should be the same as “< infile ls -l | wc -l > outfile”
는 “< infile ls -l | wc -l > outfile” 와 같이 동작하여야 합니다.

$> ./pipex infile ``grep a1'' ``wc -w'' outfile
should be the same as “< infile grep a1 | wc -w > outfile”
는 “< infile grep a1 | wc -w > outfile” 와 같이 동작하여야 합니다.

