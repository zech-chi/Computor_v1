# Computor v1

A small C++ program that solves polynomial equations of degree 2 or lower. It is a 42 school project.

```console
$ make
$ ./computor "5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0"
Reduced form: 4 * X^0 + 4 * X^1 - 9.3 * X^2 = 0
Polynomial degree: 2
Discriminant is strictly positive, the two solutions are:
0.905239
-0.475131
```

Without an argument, it reads the equation from standard input. Every term must look like `a * X^p`; a lone `0` also works.

## How it works

```mermaid
flowchart LR
    IN(["equation"]) --> P["<b>Parse</b><br/>text to terms"]
    P --> R["<b>Reduce</b><br/>add up each power"]
    R --> D["<b>Degree</b><br/>highest power left"]
    D --> S["<b>Solve</b><br/>degree 0, 1 or 2"]
    S --> OUT(["solutions"])
    P -. "bad input" .-> E(["error, exit code 1"])

    classDef step fill:#dbeafe,stroke:#2563eb,color:#111827
    classDef edge fill:#f3f4f6,stroke:#6b7280,color:#111827
    classDef bad fill:#fee2e2,stroke:#dc2626,color:#111827
    class P,R,D,S step
    class IN,OUT edge
    class E bad
```

## One equation, step by step

```mermaid
flowchart TB
    A["5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0"]
    A -- "left side: keep signs" --> L["+5 · X⁰<br/>+4 · X¹<br/>-9.3 · X²"]
    A -- "right side: flip signs" --> R["-1 · X⁰"]
    L --> M["<b>Add up each power</b><br/>X⁰: 5 - 1 = 4<br/>X¹: 4<br/>X²: -9.3"]
    R --> M
    M --> D["<b>Δ = b² - 4ac</b><br/>4² - 4 × (-9.3) × 4 = 164.8"]
    D --> X1(["x₁ = 0.905239"])
    D --> X2(["x₂ = -0.475131"])

    classDef step fill:#dbeafe,stroke:#2563eb,color:#111827
    classDef edge fill:#f3f4f6,stroke:#6b7280,color:#111827
    classDef good fill:#dcfce7,stroke:#16a34a,color:#111827
    class L,R,M,D step
    class A edge
    class X1,X2 good
```

## How it picks a solution

```mermaid
flowchart TB
    Q{"Degree?"}
    Q -- "nothing left<br/>0 = 0" --> ALL(["every real number"])
    Q -- "0" --> NONE(["no solution"])
    Q -- "1" --> ONE(["x = -b / a"])
    Q -- "2" --> DELTA{"Δ = b² - 4ac"}
    Q -- "3 or more" --> STOP(["can't solve"])
    DELTA -- "Δ > 0" --> POS(["2 real solutions<br/>(-b ± √Δ) / 2a"])
    DELTA -- "Δ = 0" --> ZERO(["1 real solution<br/>-b / 2a"])
    DELTA -- "Δ < 0" --> NEG(["2 complex solutions<br/>-b / 2a ± i√(-Δ) / 2|a|"])

    classDef ask fill:#fef3c7,stroke:#d97706,color:#111827
    classDef good fill:#dcfce7,stroke:#16a34a,color:#111827
    classDef bad fill:#fee2e2,stroke:#dc2626,color:#111827
    class Q,DELTA ask
    class ALL,ONE,POS,ZERO,NEG good
    class NONE,STOP bad
```

In degree 1, `a` is the coefficient of `X^1` and `b` is the constant.

Three details about degree 2:

- **Δ almost 0:** 0.1 or 0.6 are not exact in a `double`, so Δ can come out as a tiny number instead of 0. When |Δ| ≤ 10⁻¹² × b², it counts as 0.
- **Two real solutions:** subtracting two close numbers loses digits. So the formula is only used for the solution where `b` and √Δ add up, and the other one comes from x₁ × x₂ = c / a.
- **Complex solutions:** they are printed as fractions, like `-1/5 + 2i/5` in the subject. `to_fraction` tries the denominators 1, 2, 3... up to 1000 and keeps the first one that gives a whole numerator. If none does, it prints a decimal.

## The square root

The program doesn't use a math library. `my_sqrt` finds √n with a binary search: try the middle of a range, then keep the half that contains the answer.

```mermaid
flowchart LR
    S(["n"]) --> G["low = 0<br/>high = n + 1"]
    G --> M["middle = (low + high) / 2"]
    M --> T{"middle = low<br/>or high?"}
    T -- "no" --> C{"middle² > n?"}
    C -- "yes, too big" --> H["high = middle"]
    C -- "no" --> L["low = middle"]
    H --> M
    L --> M
    T -- "yes, nothing left between" --> R(["√n = low"])

    classDef step fill:#dbeafe,stroke:#2563eb,color:#111827
    classDef ask fill:#fef3c7,stroke:#d97706,color:#111827
    classDef edge fill:#f3f4f6,stroke:#6b7280,color:#111827
    class G,M,H,L step
    class C,T ask
    class S,R edge
```

The root of a number below 1 is bigger than the number itself (√0.01 = 0.1), so the search goes up to n + 1, which is always big enough. It stops when no `double` is left between `low` and `high`.

## Who does what in the code

```mermaid
flowchart LR
    MAIN["<b>main.cpp</b><br/>reads the equation"]
    MAIN -- "1. text" --> PARSE["<b>parsing.cpp</b><br/>Parsing::parse"]
    PARSE -- "2. list of terms" --> MAIN
    MAIN -- "3. list of terms" --> POLY["<b>Polynomial.cpp</b><br/>reduce, print, solve"]
    POLY -- "my_sqrt, my_abs, to_fraction" --> UTILS["<b>Utils.cpp</b><br/>math helpers"]

    classDef step fill:#dbeafe,stroke:#2563eb,color:#111827
    classDef edge fill:#f3f4f6,stroke:#6b7280,color:#111827
    class MAIN,PARSE,POLY step
    class UTILS edge
```
