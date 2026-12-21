# Diario de investigación — Problema de Erdős #1073

Objetivo: estudiar A(x) = #{u < x compuesto : u | n!+1 para algún n} y la pregunta
de si A(x) ≤ x^{o(1)} (https://www.erdosproblems.com/1073), para enviarlo a
erdosproblemaday.com. El texto matemático está en `proof.md`, el código en `code/`
(véase `code/README.md`), los datos en `data/` y la formalización en `lean/`.

## 2026-12-21

### Inicio
- Repositorio creado. Identidad de git: nombre público y correo `noreply` de GitHub;
  no se usa ningún correo personal.
- Revisión bibliográfica y de estado delegada a un agente (`notes/literature.md`).

### Cálculo exacto
- `code/sweep.c` y `code/combine.py` reproducen los nueve valores certificados por la web:
  A(10²)=1, A(10³)=7, A(10⁴)=28, A(10⁵)=60, A(10⁶)=131, A(10⁷)=290, A(10⁸)=719,
  A(1,5·10⁸)=850 y A(2·10⁸)=960.
- **Versión vectorizada** de `sweep.c`:
  - para q² ≥ X, un bucle NEON de 16 carriles sin paso de corrección (Lema C1);
  - para q pequeños, 8 carriles intercalados;
  - unidades de trabajo geométricas, que arreglan el desequilibrio de carga.

  10¹¹ pasa de 21 s a 2,5 s. Su lista de pares coincide con la de la versión original en las
  líneas de datos para todos los X probados, de 10² a 10¹¹.
- **Valores nuevos:** A(10⁹)=1837, A(10¹⁰)=4562, A(10¹¹)=11602, A(10¹²)=29985 y
  A(10¹³)=78773.
- **Verificación independiente:**
  - `verify_sweep.c` (otra criba, aritmética de Montgomery, sin coma flotante ni atajos)
    coincide con `sweep` para X = 10², 10⁴, 10⁶, 10⁸, 2·10⁸ y 10⁹;
  - `brute.c` (desde la definición) coincide en 10⁶, 10⁸ y 2·10⁸ (u y todos sus testigos);
  - la lista hasta 2·10⁸ obtenida de la de 10¹³ es idéntica a la de `brute`.

### Literatura (agente; `notes/literature.md`)
- El problema sigue abierto. Nadie está marcado como «trabajando en ello» y no hay envíos
  sobre #1073 ni en erdosproblemaday ni en mathmining.
- **Preprint de B. Jain** (Zenodo, 12-12-2026; sin revisión; escrito con Claude):
  - A(x) ≪ x/√(log x · log log x);
  - lista completa hasta 10¹²;
  - heurística (16+2√2)√x/(log x)², con tres familias deterministas de testigos.
- La edición pendiente de OEIS da recuentos hasta 10¹³ (78 773, igual que el nuestro).
- Garaev–Luca–Shparlinski 2004, Teorema 12 (y Stewart 1976): las soluciones de n! ≡ λ
  (mod p) en un intervalo de longitud N son O(N^{2/3}).
- Nuestra lista hasta 10¹² es **idéntica** a la de Jain: mismos u y mismos testigos.
  Ningún u < 10¹² tiene más de un testigo.

### Revisión adversarial del primer borrador (`notes/review_proof_1.md`)
- **Sin errores fatales:** el Teorema 1 con c₀ = 0,8561… es correcto. El revisor recalculó
  las constantes y probó el Lema C1 con 10⁷ casos.
- **Tres problemas serios:**
  1. faltaba citar el trabajo previo (Jain, OEIS);
  2. la constante heurística 16 estaba mal: faltaban las familias de semifactoriales y la
     correcta es 16+2√2, como también encontramos nosotros;
  3. las afirmaciones de cálculo iban más allá de lo verificado.
- **Nueve puntos menores.** Todos se han corregido en `proof.md` v2.

### Mejora del Teorema 1 (θ = 2/3)
- **Nuevo Lema 5:** cuenta por el menor factor primo y el testigo:
  H_s(Y) ≤ Σ_{p<Y} g(p)·C(p+s−4, s−1).
- **Con g(p) ≤ 3p^{2/3}** (Lema 8, hoy Lema 6; prueba propia con constante explícita), la constante baja
  de 0,8561 a **c = Σ_s I_s(3/(3s+2)) = 0,5925…**. La versión sin el Hecho 7 da 2,4333….
- **Observación general:** g(p) ≤ p^{o(1)} implicaría A(x) = o(x/log x).
- Pendiente: segunda revisión adversarial de la nueva §2 (hecha: véase «Segunda revisión
  adversarial»).

### Heurística y distribución de g(p)
- `code/model.c` es una implementación propia del modelo de Jain. Datos frente a modelo:
  10⁸ → 719/753, 10⁹ → 1837/1819 (cifras de una versión con un error en los bucles; véase
  «Tercera revisión»: con el cálculo exacto son 719/769 y 1837/1846).
- Ley límite para g(p),
  g(p) = 1 + B + 2·Pois(1/4) + Pois(1/2), con B ~ Bernoulli(1/2) si p ≡ 3 (mod 4) y B = 0
  si p ≡ 1 (mod 4). Sale de la estructura de pares del Lema 3.
  **Corrección (revisión 2):** no es nueva. Es el modelo de Beeren–Harvey–Trudgian (2013)
  para n! ≡ +1, que se traslada a g(p) porque n ↦ p−1−n lleva los testigos pares a las
  soluciones pares de n! ≡ +1. Lo nuevo es enunciarla para g(p) y contrastarla con g(p) exacto.
- Con datos exactos para los 227 647 primos ≤ 3,16·10⁶:
  - P(g=1) = 0,47405 frente a 0,47237 del modelo (p ≡ 1 mod 4);
  - P(g=1) = 0,23621 frente a 0,23618 (p ≡ 3 mod 4);
  - χ² = 16,4 (7 g.l.) y 4,65 (7 g.l.).

  Responde heurísticamente a los Problemas C y D de Hardy–Subbarao.

### Lean
- Instalado elan 4.5.0 en `~/.elan`, sin tocar el PATH. Proyecto `lean/` con Lean v4.34.1 y
  Mathlib v4.34.1, las mismas versiones que formal-conjectures.
- `Defs.lean` copia literalmente `Nat.Composite` y `Erdos1073.A`; `code/check_lean_defs.sh`
  comprueba que son idénticas.

### Lean compilado
- Corregidos tres errores de `Basic.lean` (un nombre de lema de Mathlib que había cambiado,
  una reescritura que también tocaba el `n` dentro de `n!` y un signo) y los avisos de
  tácticas obsoletas. Todo compila sin avisos.
- `A 10000 = 28` por evaluación en el núcleo (46 s) y `960 ≤ A 200000000` con 960
  certificados comprobados por el núcleo (381 s).
- `lean/CheckAxioms.lean`: todos los teoremas dependen solo de `propext`, `Classical.choice`
  y `Quot.sound`; no hay `sorry` ni `native_decide`.

### Cálculo hasta 10¹⁴
- **A(10¹⁴) = 211 588** (barrido de 2 625 s con 13 hilos; 2 144 567 pares).
- 210 892 son productos pq, 7 cuadrados (todos por debajo de 10⁶), 648 con Ω = 3 y 41 con
  Ω ≥ 4. Ningún u < 10¹⁴ tiene dos testigos.
- La lista coincide con los dos b-files de OEIS (4 562 términos por debajo de 10¹⁰ y 10 000
  hasta 7,0·10¹⁰).

### Verificador independiente más rápido, y un error cazado
- La versión 1 de `verify_sweep.c` tardaría unas 25 h en 10¹⁴. Se reescribió en dos pasos:
  forma de Montgomery de n por suma, primos grandes de 8 en 8 intercalados y criba de un bit
  por impar. En 10¹² baja de 715 s a 122 s.
- **Error encontrado:** la versión intermedia daba 4 pares de más en 10¹². Eran duplicados:
  un error de ±1 al pasar de índices de enteros a índices de impares hacía que el número de
  frontera entre dos bloques, si era impar, se procesara en los dos. La comparación con
  `sweep.c` lo detectó, que es para lo que existe.
- Se corrigió y se añadieron dos controles: el programa comprueba que los bloques cubren cada
  impar exactamente una vez, y el registro anota el número de primos procesados, que debe ser
  π((X−1)/2) − 1 y coincidir con la versión 1. La versión final coincide con la 1 en primos
  y pares hasta 10¹².

### Segunda revisión adversarial (`notes/review_proof_2.md`)
- **Sin errores fatales.** El Teorema 1 es correcto y todas las constantes publicadas también
  (cuadratura propia del revisor, contrastada con la identidad de Buchstab).
- **Un problema serio, de novedad:** la ley de g(p) ya estaba, como heurística, en
  Beeren–Harvey–Trudgian 2013 para n! ≡ +1. Ahora se cita y se presenta como su modelo
  trasladado a g(p) (observación 4.3 de `proof.md`).
- **Ocho puntos menores, todos corregidos en `proof.md` v3:**
  - la observación 2.3.2 se ha reescrito;
  - la 2.3.1 se ha reforzado: basta una cota media de g(p);
  - la cita de Stewart pasa a Stewart 2004;
  - el χ² se da por rangos;
  - la novedad de los recuentos por encima de 10¹² se ha matizado;
  - se ha corregido el enunciado del Lema 3;
  - se ha corregido el coste del §5 y descrito el atajo n₀(q);
  - se han corregido la cabecera de `sweep.c` y `data/SHA256SUMS`, y se han renumerado los
    lemas (el antiguo Lema 8 es ahora el 6, y el antiguo 6 es el 8).

### g(p) hasta 10⁷ (664 579 primos)
- Medias de 2,0018 y 2,4957, frente a 2 y 2,5 del modelo.
- χ² global de 10,08 (p = 0,18) y 6,01 (p = 0,54) (corregido tras la tercera revisión: la
  última clase usa ahora la cola exacta del modelo).
- La desviación de 2–3σ que se veía en p ≡ 1 (mod 4) entre 10⁶ y 3,16·10⁶ no se repite
  entre 3,16·10⁶ y 10⁷ (χ² = 7,64, p = 0,37).
- El índice central es testigo en el 49,979 % de los p ≡ 3 (mod 4).
- La predicción del modelo de Jain queda a menos del 1,2 % de A(x) entre 10⁹ y 10¹⁴; en
  10¹⁴ da 211 422, frente a 211 588 reales. **Superado:** esas cifras venían de una versión
  de `model.c` con un error; véanse «Tercera revisión» y «Cuarta revisión» (cifras vigentes:
  1,72 % desde 10⁹, 0,45 % desde 10¹²).

### Lema 6 (cota de Stewart) en Lean
- Nuevo `lean/Erdos1073/Stewart.lean`: para todo primo p, todo residuo c y todo intervalo
  [a, a+N) con a + N ≤ p, el número J de n del intervalo con n! ≡ c cumple J³ ≤ 27N²
  (`card_factorial_eq_cube_le`); en particular g(p)³ ≤ 27p² (`card_witnesses_cube_le`).
- Es la única entrada del Teorema 1 propia de los factoriales; el resto de la demostración es
  criba (Mertens), que Mathlib v4.34.1 no tiene.
- La demostración es la clásica de Stewart (raíces del polinomio X(X+1)⋯(X+h−1) − 1), con una
  variante del recuento que evita ordenar las soluciones. Compiló a la primera (44 s) y solo usa
  los tres axiomas estándar.
- Nuevo `lean/Erdos1073/Elementary.lean`: Lema 2 (Ω(n!+1) ≤ n − 1 para n ≥ 2) y Corolario 4
  (para primos p < q, pq | (p−1)!+1 ⟺ q | (q−p)! − (−1)^{q−p}).
- Nuevo `lean/Erdos1073/Lemma5.lean`: el Lema 5, el ingrediente nuevo del Teorema 1. Todo
  conjunto finito de compuestos u con testigo, Ω(u) = s ≥ 2 y P⁻(u) < Y tiene a lo sumo
  Σ_{p<Y} g(p)·C(p+s−4, s−1) elementos, con g definida exactamente como en `proof.md`. También
  g(p)³ ≤ 27p². Con esto, todas las piezas del Teorema 1 propias de los factoriales (Lemas 1, 2,
  5 y 6) están formalizadas; falta solo la parte de criba (Hecho 7, Lema 8 y los pasos 2–3), que
  necesita los teoremas de Mertens. `check_lean.sh` informa ahora de 21 teoremas (incluida la forma con conjuntos: el conjunto es finito y H_s(Y) cumple la cota).

### Verificación independiente hasta 10¹³
- `verify_sweep` v3 a 10¹³: IDÉNTICO al barrido principal (732 657 pares, 177 291 661 648 primos
  procesados, 1 232 s con 13 hilos).
- Fuerza bruta a 10⁹: idéntica (1 837 compuestos). `check_table` a 10¹³: 78 773 filas, 0 fallos.

### Segunda comprobación del estado de las webs (21-12-2026, de madrugada)
- erdosproblems.com/1073 rechaza las descargas automáticas (403); no se ha podido leer.
- erdosproblemaday.com/problem/1073: «Open», base de datos actualizada el 2025-10-05. Solo
  figura el informe propio del sitio (28-07-2026, PARTIAL, A(x) ≤ (1+o(1))x/loglog x y
  A(2·10⁸) = 960). No menciona cotas de tipo x/log x.
- erdosproblemaday.com/submissions: ningún envío visible sobre #1073 (569 recibidos, 200
  publicados; los más recientes, del 20-12-2026).
- mathmining.xyz: un rubí es un resultado parcial verificado por erdosproblemaday; el primero
  de cada problema vale 2 puntos, el 2.º y el 3.º 1 punto, los cuatro siguientes 0,5 y los cinco
  siguientes 0,3 (máximo 7,5 por problema). Las entregas anónimas no entran en la
  clasificación; hay que firmar siempre con el mismo nombre. La verificación de la cuenta es
  manual: usuario de GitHub y enlace a una entrega propia que aporte un repositorio propio.

### Tercera revisión adversarial (`notes/review_proof_3.md`)
- Veredicto: 0 errores fatales, 1 grave, 3 menores y 9 detalles. Ninguno afecta al Teorema 1,
  a los valores exactos de A(x), a las listas ni a los enunciados formales.
- **Grave: `model.c`.** Los bucles de los términos sin cuadrados con Ω ≥ 3 paraban un nivel
  antes de tiempo y perdían el 63 % del término con Ω = 3 en 10¹⁴, así que la tabla de §4.2 y
  la frase «a menos del 1,2 %» estaban mal. Corregido y, además, reescrito: `model.c` calcula
  ahora el modelo exactamente para todo u compuesto coprimo con 6 (recorrido en profundidad de
  todos los factores primos salvo el mayor, que se suma con Σ1/q). Eso elimina tres
  simplificaciones que el revisor señaló aparte (solo Ω ≤ 5; peso genérico para Ω = 4, 5; sin
  cuadrados para Ω ≥ 4), que en 10¹⁴ valían 11,6 unidades (211 837,3 → 211 848,8).
- Nuevo `code/model_check.py`: recalcula cada columna sumando W(u) directamente para todos los
  u < x en 10⁵ y 10⁶; coincide hasta la sexta cifra decimal.
- Resultado (superado en la cuarta revisión, que añade la condición n!+1 ≥ u):
  E(10¹⁴) = 211 848,8 frente a A = 211 588 (A/E = 0,999). Diferencia máxima 1,48 %
  en la malla {1, 2, 5}·10ᵏ entre 10⁹ y 10¹⁴ (en 2·10¹⁰) y 0,50 % en las potencias de diez.
  El término con Ω ≥ 3 predice 679,1 frente a 689 observados en 10¹⁴; el cociente observado
  entre previsto sube de 0,75 (10⁹) a 1,01 (10¹⁴). Salida en `data/model_1e14.txt`; la tabla
  sale de `code/model_table.py`.
- **Menores:** descripción del cálculo y comparación con Jain (ahora con sus valores sin
  truncar, 1789,6 … 29666, que reproducimos al 0,13 %); cita de e₂ (Conjeturas 2 y 3 de BHT,
  comprobado en el fuente de arXiv:1310.2691); dos citas de la revisión 2 sustituidas por
  comprobaciones propias.
- Nuevo `code/check_remark43.c`: la Observación 4.3 caso por caso para los 41 536 primos
  5 ≤ p ≤ 5·10⁵ (0 fallos, 66 s); g(p) coincide con el fichero de pares en todos. Reproduce
  además dos cifras de BHT: 429 de 1 229 primos sin soluciones por debajo de 10⁴ y su Tabla 2.
  `pairstats.py` reproduce la Tabla 2 completa hasta 10⁷ (619/310, 4 808/2 418,
  39 322/19 704, 332 398/166 270).
- Nuevo `code/prime_counts.c` (método de Lucy): π((X−1)/2) − 1 coincide con lo que imprime
  el verificador de 10⁹ a 10¹³; en 10¹⁴ debe dar 1 638 923 764 566. El coste exacto es
  0,7130 X en 10¹³, así que el texto dice ahora «unos 0,71 X».
- Detalles: χ² con la cola exacta (21,28 → 21,31, etc.; un p-valor pasa de 0,19 a 0,18);
  g = 12 lo alcanzan cuatro primos; intervalos de la Observación 4.3; referencia a la
  Observación 2.3.1; historial del verificador (la versión 1 no imprimía recuentos de primos);
  la verificación independiente a 10¹² cierra el hueco de 39 términos de Jain; nombres
  antiguos en `pairstats.py` y en este diario.

### Cuarta revisión adversarial (`notes/review_proof_4.md`)
- Veredicto: 0 errores fatales, 1 grave, 1 menor y 10 detalles. Todo lo de la revisión 3 estaba
  corregido. Ninguno afecta al Teorema 1, a los valores exactos, a las listas ni a Lean.
- **Grave: el modelo contaba índices imposibles.** Un testigo de u cumple n!+1 ≥ u, y la
  versión anterior de `model.c` sumaba también los n con n!+1 < u (en este rango, n ≤ 16).
  Ahora `model.c` impone esa condición (columnas E…) y conserva la versión sin ella (columnas
  U…). El exceso T(x) vale 40,3 en 10⁹ (2,2 %) y 89,8 en 10¹⁴ (0,04 %). Con el modelo
  truncado: diferencia máxima con A de 1,72 % en la malla desde 10⁹ (en 10⁹), 0,98 % desde
  10¹¹ y 0,45 % desde 10¹²; en las potencias de diez 1,72, 1,17, 0,98, 0,45, 0,18 y 0,08 %.
  Lo observado con Ω ≥ 3 queda entre 0,93 y 1,10 veces el término previsto (antes
  sobraba un tercio en 10⁹–10¹⁰). Sustituye las cifras de la sección anterior.
- Las sumas Σ1/q por encima de 10⁸ ya no usan Mertens: salen de tablas de Lucy en coma
  flotante (como `prime_counts.c`, con peso 1/q), comprobadas al arrancar contra la criba
  (desviación 9·10⁻¹⁵). La aproximación anterior solo movía el total sin truncar 0,02 en 10¹³
  y 0,15 en 10¹⁴, por debajo de las cotas del revisor (0,09 y 0,71).
- Nuevo `code/model_naive.c`: suma W(u) número a número, con criba segmentada, hasta 4·10⁹.
  `model_check.py --deep` lo compara con `model.c` en los 23 puntos de la malla hasta 2·10⁹,
  con T0 = 10⁸ y con T0 = 10⁵ (que obliga a usar las tablas de Lucy): coinciden las 14
  columnas en las seis cifras decimales impresas. `model.c` tarda ahora 1 min 46 s hasta 10¹⁴.
- **Menor: nuestro modelo es una variante del de Jain.** Sus convenciones de segundo orden
  son otras (1/((p−1)(q−1)) en vez de 1/(pq); R(p,q) cuenta todos los n < p; sin corrección
  para q ≡ 1 mod 4; sin Ω ≥ 3). La comparación del 0,13 % no era homogénea y se ha quitado. La
  homogénea, con truncamiento en los dos lados: nuestro E₂ + E_sq queda un 0,32, 0,14, 0,06 y
  0,02 % por debajo de su F(x) en 10⁹–10¹². §4.1 enumera las cinco diferencias; README,
  `body.md` y la cabecera de `model.c` dicen «nuestra versión del modelo».
- Detalles corregidos: B^∓ definido en la Observación 4.3; versión formal del Lema 6 (para p
  impar; `g_cube_le` lo da para g); §6 «de los teoremas principales»; Bonferroni (0,00334 × 8 =
  0,027) en §4.3 y en `body.md`; 14 hilos (no 13) en la ejecución principal de 10¹⁴;
  `prime_counts` tarda unos 11 s.

### Quinta revisión adversarial (`notes/review_proof_5.md`)
- Veredicto: 0 errores fatales, 0 graves, 2 menores y 8 detalles. Todo lo de la revisión 4
  está resuelto. El revisor reprodujo `model.c` por tres vías propias: suma directa hasta 10¹⁰
  (las 14 columnas), T(x) por otro método hasta 10¹⁴ (diferencia ≤ 2·10⁻⁶) y tablas de Lucy
  en doble-doble (diferencia ≤ 2·10⁻¹³).
- **Menor 1: E⁰ (sin truncar) está más cerca de A que E en 10 de los 16 puntos.** El texto
  decía «ligeramente más cerca en 10⁹ y 10¹⁰». Corregido. El revisor proponía apoyar E en los
  recuentos con Ω ≥ 3, pero al comprobarlo vi que en 10¹⁴ favorecen a E⁰ (689 observados
  frente a 679,1 y 627,5). El texto dice ahora que los datos no separan los dos modelos, y que
  usamos E porque lo que quita no puede ocurrir (por ejemplo, el único miembro múltiplo de 5
  es 25).
- **Menor 2: el término de Jain para n = (q−1)/2 no lleva la condición n!+1 ≥ u.** Con esa
  lectura, su fórmula reproduce su Tabla 1 con todas las cifras impresas. Lo comprobé con un
  programa propio, `code/jain_F.c`: 18,47, 49,51, 122,85, 297,06, 720,01 y 1 771,43 de 10⁴ a
  10⁹. Ese término aporta 0,625 (u = 6 y u = 35); las convenciones 1–3 explican el resto de la
  diferencia (5,0 de 5,6 unidades en 10⁹). Convenciones 2 y 5 reescritas.
- Detalles: cota O((log x/loglog x)²) para el efecto del truncamiento; el exceso con Ω ≥ 3
  desde 2·10¹² (2,5σ en 10¹⁴, 2,8σ en [10¹², 10¹⁴)) se describe y su origen queda abierto;
  Bonferroni deja 0,027 < 0,05, así que la lectura de fluctuación se apoya en el rango mayor y
  en el p-valor conjunto; docstrings de `Stewart.lean` (recompilado: LEAN OK); fila de
  `check_lean.sh`; tiempo de `model_naive`; dos erratas de este diario. El tiempo de 10¹⁴ del
  verificador queda en la sección siguiente.

### Verificación independiente hasta 10¹⁴
- `verify_sweep` v3 a 10¹⁴: IDÉNTICO al barrido principal (2 144 567 pares, mismo SHA-256 de
  las líneas de datos). Procesó 1 638 923 764 566 primos, exactamente π((10¹⁴−1)/2) − 1 según
  `prime_counts.c`. Tardó 12 512 s (3,5 h) con 13 hilos. Con esto, la lista de pares está
  confirmada por dos programas independientes en todas las potencias de diez de 10⁹ a 10¹⁴.
- Fuerza bruta (`brute.c`, desde la definición) a 10¹⁰: idéntica, 4 562 compuestos y todos sus
  testigos (1 798 s con 13 hilos).
- Comprobaciones 7 y 8 de `COMPROBACIONES.md`, ejecutadas tal como están escritas (4 hilos):
  `A(100000000) = 719` e `IDENTICAL`, en menos de un segundo cada una.

### Tercera comprobación del estado de las webs (21-12-2026, 07:35, antes de publicar)
- erdosproblemaday.com/problem/1073: sigue «Open» (base de datos del 2025-10-05). Solo figura
  el informe propio del sitio (28-07-2026, PARTIAL).
- erdosproblemaday.com/submissions: 591 recibidos y 200 publicados, los más recientes del
  20-12-2026; ninguno sobre #1073.
- erdosproblemaday.com/submit: los campos del formulario son los que describe
  `submission/ENVIO.md` (número, tipo, enlaces, texto de hasta 20 000 caracteres, herramientas
  de hasta 400, nombre, correo, el campo trampa «Website» y la casilla de publicación).
- mathmining.xyz: #1073 no tiene ninguna gema. Un resultado parcial verificado da un rubí de
  2 puntos; los siguientes en el mismo problema valen igual o menos.

### Los 960 valores certificados por la web
- Releído el encargo punto por punto antes de cerrar. El objetivo 2 pide reproducir los 960
  valores de la web. Su informe publica el recuento, la huella de su certificado y su
  estructura; nuestra lista reproduce todo lo comprobable: 960 compuestos por debajo de
  2·10⁸, 241 de ellos en [10⁸, 2·10⁸), 922 semiprimos libres de cuadrados, exactamente 8 no
  libres de cuadrados y un único testigo cada uno. Término a término ya coincidía con el
  b-file de OEIS (hasta 7·10¹⁰) y con la lista de Jain. Añadido a la §5 de `proof.md`.
