# pipex

> 42 Seoul · 셸 파이프라인을 직접 구현 (C)

`pipe`, `fork`, `dup2`, `execve`로 셸의 파이프와 리다이렉션을 재현합니다.

```bash
./pipex infile "cmd1" "cmd2" outfile
# 셸에서 아래와 같은 동작
< infile cmd1 | cmd2 > outfile
```

## 주요 기능

### Mandatory
- 명령어 2개를 파이프로 연결
- `PATH` 환경 변수에서 실행 파일 경로 탐색
- 파일과 명령 오류 처리

### Bonus
- **여러 단계 파이프**: `./pipex infile "cmd1" "cmd2" ... "cmdN" outfile`
- **here_doc**: `./pipex here_doc LIMITER "cmd1" "cmd2" outfile`
  → `cmd1 << LIMITER | cmd2 >> outfile`

## 빌드 및 실행

```bash
make          # mandatory
make bonus    # bonus
./pipex infile "ls -l" "wc -l" outfile
```

## 구조

```
mandatory/   main.c, pipex_util.c
bonus/       main_bonus.c, fork.c, pipex_util*_bonus.c
libft/       자체 C 표준 라이브러리 (+ ft_printf)
```
