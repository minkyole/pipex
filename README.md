<div align="center">

# 🔗 pipex

**셸 파이프라인을 직접 만들어 보기**

![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=white)
![Unix](https://img.shields.io/badge/Unix-555555?style=for-the-badge&logo=linux&logoColor=white)
![42 Seoul](https://img.shields.io/badge/42_Seoul-000000?style=for-the-badge&logo=42&logoColor=white)

*`pipe` · `fork` · `dup2` · `execve`*

</div>

---

## 📖 소개

셸의 파이프와 리다이렉션을 시스템 콜로 직접 재현합니다.

<table>
<tr><th>pipex</th><th>같⁠은 동⁠작⁠의 셸 명⁠령</th></tr>
<tr>
<td><code>./pipex infile "cmd1" "cmd2" outfile</code></td>
<td><code>&lt; infile cmd1 | cmd2 &gt; outfile</code></td>
</tr>
<tr>
<td><code>./pipex infile "c1" "c2" ... "cN" outfile</code></td>
<td><code>&lt; infile c1 | c2 | ... | cN &gt; outfile</code></td>
</tr>
<tr>
<td><code>./pipex here_doc LIMITER "cmd1" "cmd2" outfile</code></td>
<td><code>cmd1 &lt;&lt; LIMITER | cmd2 &gt;&gt; outfile</code></td>
</tr>
</table>

## 🔁 동작 원리

```mermaid
%%{init: {"flowchart": {"htmlLabels": false}} }%%
flowchart TD
    IN[infile] -->|dup2 → stdin| C1[자식 1: cmd1]
    C1 -->|stdout → pipe| P((pipe))
    P -->|pipe → stdin| C2[자식 2: cmd2]
    C2 -->|dup2 → stdout| OUT[outfile]
```

1. `pipe()`로 파이프 생성
2. `fork()`로 명령마다 자식 프로세스 생성
3. `dup2()`로 표준 입출력을 파일과 파이프에 연결
4. `PATH`에서 실행 파일을 찾아 `execve()`
5. 부모는 사용하지 않는 fd를 닫고 `wait()`로 자식 종료를 기다림

## ✨ 주요 기능

| | Mandatory | Bonus |
|:---:|:---:|:---:|
| 명⁠령 2개 파⁠이⁠프 | ✅ | ✅ |
| 여⁠러 단⁠계 파⁠이⁠프 | | ✅ |
| here_doc (`<<`, `>>`) | | ✅ |
| `PATH` 탐⁠색 · 오⁠류 처⁠리 | ✅ | ✅ |

## 🚀 빌드 및 실행

```bash
make          # mandatory
make bonus    # bonus
./pipex infile "ls -l" "wc -l" outfile
```

## 🗂️ 구조

```
pipex/
├── mandatory/    main.c, pipex_util.c
├── bonus/        main_bonus.c, fork.c, pipex_util*_bonus.c
└── libft/        자체 C 표준 라이브러리 (+ ft_printf)
```
