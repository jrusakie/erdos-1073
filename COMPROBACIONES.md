# Comprobaciones que puedes hacer tú

No hace falta saber matemáticas. Cada comprobación es un comando que se copia en el
Terminal, desde la carpeta del proyecto, junto con lo que debe salir. Si sale otra cosa, algo
está mal y no conviene enviar nada hasta aclararlo.

Para abrir el Terminal en la carpeta del proyecto:

```sh
cd ~/Documents/MathProblem
```

## 1. Los números de la tabla coinciden con los ya publicados (unos segundos)

```sh
python3 code/check_counts.py data/list_100000000000000.txt
```

Debe terminar en `TODO COINCIDE`. Compara nuestra tabla con tres fuentes:

- los 10 valores certificados por la propia web erdosproblemaday;
- el recuento de Jain hasta un billón (10¹²);
- el recuento hasta 10¹³ de una edición de OEIS pendiente de aprobar.

## 2. Comprobación al azar de 20 números, sin usar nuestros programas (1–2 minutos)

```sh
python3 code/spot_check.py data/list_100000000000000.txt 20
```

Elige 20 números al azar de la tabla y comprueba cada uno con la aritmética exacta de
Python: que es compuesto y que divide a n!+1 para el n indicado. Cada línea debe acabar en
`OK` y la última línea debe ser `20/20 OK`. Puedes repetirlo cuantas veces quieras: cada vez
salen números distintos.

## 3. Un ejemplo a mano (instantáneo)

El cuarto número de la lista es 437 = 19 · 23, y debe dividir a 18! + 1:

```sh
python3 -c "import math; print((math.factorial(18) + 1) % 437)"
```

Debe salir `0`, que significa que la división es exacta.

## 4. Las huellas digitales de los datos (instantáneo)

```sh
shasum -a 256 -c data/SHA256SUMS
```

Cada línea debe decir `OK`. Esto confirma que los ficheros de datos son exactamente los
que se calcularon y que no se han modificado.

## 5. Lean confirma las partes formalizadas (unos 10 minutos)

Lean es un programa que revisa demostraciones paso a paso y no acepta nada que no esté
demostrado. Este comando compila todo el proyecto de Lean y después pregunta a Lean de qué
depende cada teorema:

```sh
./code/check_lean.sh
```

La última línea debe ser `LEAN OK: 21 theorems, axioms propext, Classical.choice, Quot.sound only`.
Significa que los 21 teoremas solo usan los tres axiomas estándar de Lean: no hay huecos
(`sorry`) ni atajos que se salten la revisión (`native_decide`). La primera vez descarga
unos 8 GB de Mathlib, la biblioteca matemática de Lean.

## 6. La definición de Lean es la oficial (unos segundos; necesita internet)

```sh
./code/check_lean_defs.sh
```

Debe terminar en `OK: definitions match formal-conjectures@main`. Esto confirma que hemos
usado, letra por letra, la definición del problema que publica Google DeepMind en Formal
Conjectures, y no una versión retocada.

## 7. Repetir un cálculo pequeño desde cero (menos de un minuto)

```sh
mkdir -p code/bin
clang -O3 -mcpu=native -ffp-contract=off -pthread -o code/bin/sweep code/sweep.c
./code/run_main.sh 100000000 4
```

Debe salir `A(100000000) = 719`, el mismo valor que certifica la web para 10⁸.

## 8. El segundo método, independiente, da lo mismo (menos de un minuto)

Después del punto 7:

```sh
clang -O3 -mcpu=native -pthread -o code/bin/verify_sweep code/verify_sweep.c
./code/run_verify.sh 100000000 4
```

Debe terminar en `-> IDENTICAL`. Es un segundo programa, escrito por separado y con otra
aritmética, que repite el cálculo sin atajos y compara su resultado, línea a línea, con el
del punto 7. Los resultados de esta comparación hasta 10¹⁴ están en `data/verification.log`.

## 9. El modelo heurístico, contra una suma hecha a mano (opcional, unos segundos)

```sh
clang -O3 -o code/bin/model code/model.c -lm
python3 code/model_check.py
```

La última línea debe ser `MODEL CHECK OK`. El programa del modelo (§4.2 de `proof.md`)
calcula su predicción agrupando muchos números en cada suma; este script la repite número a
número, de la forma más directa posible, y compara todas las columnas en 10⁵ y 10⁶.

Versión más larga (medio minuto), que llega hasta 2·10⁹ con un segundo programa en C:

```sh
clang -O3 -o code/bin/model_naive code/model_naive.c -lm
python3 code/model_check.py --deep
```

También debe terminar en `MODEL CHECK OK`.

## 10. Una identidad de la §4.3, primo a primo (opcional, alrededor de un minuto)

```sh
clang -O2 -o code/bin/check_remark43 code/check_remark43.c
./code/bin/check_remark43
```

La última línea debe ser `REMARK 4.3 CHECK OK`. Comprueba, para cada uno de los 41 536
primos entre 5 y 500 000, todos los casos de la Observación 4.3, y reproduce dos cifras
publicadas en 2013 por Beeren, Harvey y Trudgian (429 de 1 229, y su Tabla 2 hasta 10⁵).
