# Erdős #1073: estado y bibliografía

**Consulta:** 21-12-2026. **Alcance:** investigación de solo lectura. No se publicó nada, no se inició sesión en ningún sitio y no se usó git. Encargo del hilo coordinador del proyecto (T3, 27e36615).

**Leyenda de verificación**

- **[P]**: verificado hoy en la fuente primaria (página, artículo o fichero original, descargado y leído).
- **[S]**: visto solo en fuentes secundarias (lo cita otro autor; no leí el original).
- **[N]**: no verificado o no accesible.
- **[C]**: comprobación computacional mía sobre datos descargados (scripts en el scratchpad de la sesión, fuera del proyecto).
- **[I]**: inferencia o valoración mía.

Las citas literales van entre comillas y en su idioma original. En las sacadas de PDF, la extracción de texto pierde a veces símbolos (√, subíndices); si he restaurado alguno, va entre corchetes.

---

## 0. Resumen

1. **Estado.** Abierto en todas las fuentes consultadas; nadie reclama una solución. erdosproblems.com no muestra estados desde el 6-10-2026 y tiene congelados los comentarios y las *proof claims*; la base de datos comunitaria (teorth) lo da como `open`. [P]
2. **Cotas superiores.** No existe ninguna cota publicada con revisión por pares. Hay dos documentos sin revisar, ambos hechos con asistencia de IA:
   - el informe de erdosproblemaday (28-07-2026): A(x) ≤ (1+o(1)) x/log log x;
   - el preprint de **Bhav Jain** en Zenodo (12/13-12-2026): **A(x) ≪ x/√(log x · log log x)**, que coincide con el objetivo 1 del proyecto.

   No he encontrado O(x/log x) ni nada mejor en ninguna parte. Jain afirma que su método no puede bajar de x/log x. [P]
3. **Cotas inferiores.** A(x) ≫ log x/(log log x)², vía u = (p−1)!+1 (Jain, Prop. 2.3; erdosproblemaday, con constante 1−o(1)). [P]
4. **Datos.** Jain publica en GitHub la lista completa hasta 10^12 (29.985 términos, con testigos). Una edición de OEIS aún pendiente (Sumanik Singh, 16-12-2026) da recuentos hasta 10^13 (78.773). La lista de Jain coincide término a término con los b-files de OEIS, y todos sus términos son correctos y tienen un único testigo. [P][C]
5. **Heurística.** A(x) ~ (16+2√2)·√x/(log x)² ≈ 18,83·√x/(log x)² ya figura en el preprint de Jain (Conj. 5.2) y en la edición pendiente de OEIS. [P]
6. **Factoriales módulo p.** La mejor cota uniforme conocida para #{n en un intervalo de longitud N : n! ≡ a (mod p)} sigue siendo O(N^{2/3}): Garaev–Luca–Shparlinski 2004 (Teorema 12) y, antes, Stewart 1976 para N = p. No encontré mejoras, ni resultados en media sobre p para g(p) = #{n < p : n! ≡ −1 (mod p)}.

   Para el número de valores distintos de n! mod p: ≥ (√2+o(1))√p (Grebennikov–Sagdeev–Semchankau–Vasilevskii 2024) y ≫ p^{8/15} (Hu, preprint de agosto de 2026). [P]
7. **Implicación principal** [I]. Los objetivos 1–3 del proyecto ya están cubiertos, al menos como preprint, por Jain y por la edición pendiente de OEIS. Cualquier envío debe citarlos y aportar algo más: una cota mejor que x/√(log x · log log x), un cálculo más allá de 10^13 o una heurística más fina (véase §7).

---

## 1. Estado actual (comprobado el 21-12-2026)

### 1.1 erdosproblems.com/1073 [P]

Páginas descargadas con curl: https://www.erdosproblems.com/1073, `/forum/discuss/1073`, `/forum/thread/1073/proof-claims`, `/history/1073` y `/latex/1073`.

- **Enunciado literal:** "Let $A(x)$ count the number of composite $u<x$ such that $n!+1\equiv 0\pmod{u}$ for some $n$. Is it true that $A(x)\leq x^{o(1)}$?"
- **Notas literales:**
  - "A question of Erdős raised in discussions with Hardy and Subbarao [HaSu02]. The sequence of such $u$ begins\[25,121,169,437,\ldots\]and is A256519 in the OEIS."
  - "Wilson's theorem states that $u$ is prime if and only if $(u-1)!+1\equiv 0\pmod{u}$."
  - "This is mentioned in problem A2 of Guy's collection."
  - "Additional thanks to: Stijn Cambie and Wouter van Doorn"
- **Bibliografía [HaSu02]:** "Hardy, G. E. and Subbarao, M. V., A modified problem of Pillai and some related questions. Amer. Math. Monthly (2002), 554--559. (MR 1908010)".
- **Actividad:** "Proof expositions (0)" ("No proof expositions yet."), "Comments (0)", "Proof claims (0)". La página de *proof claims* dice "No proof claims have been submitted yet." y la del foro, "The ability to post new comments has been suspended."
- **Reacciones:** Likes, Open to collaboration, Currently working on, Looks difficult, Looks tractable, Could be formalisable y Working on formalising aparecen todas como "None".
- **Fechas:** "This page was last edited 06 October 2025." El historial (`/history/1073`) muestra una única revisión, fechada "2025-10-20 00:00:00". No investigué la discrepancia.
- "Formalised statement? Yes" (enlace a Formal Conjectures) y "OEIS A256519".
- **Sin etiqueta de estado.** La caja del problema usa el estilo neutro (`id="neutral"`), igual que #1, #1072, #1074 y #1095 (véase 1.2).
- Del mismo artículo [HaSu02] salen #1072 (el menor f(p) con f(p)!+1 ≡ 0 (mod p)) y #1074 (densidades de los números EHS y de los primos de Pillai).

### 1.2 Por qué no hay estado: anuncio de Thomas Bloom [P]

Entrada invitada en el blog de Terence Tao del 6-10-2026: https://terrytao.wordpress.com/2026/10/06/changes-to-the-erdos-problems-web-site/

- "A hiatus on problem comments and proof claims: I will freeze new problem comments and proof claims."
- "No problem statuses: The site will not display the statuses of any problems (e.g. open, solved, etc.). All problems will be displayed in the same neutral colour."

### 1.3 Base de datos comunitaria teorth/erdosproblems [P]

En `data/problems.yaml` (https://github.com/teorth/erdosproblems), la entrada 1073 tiene:

- `prize: "no"`; `status: open` (last_update 2025-10-05); `informal_status: open`;
- `formal_status: unformalized`; `formalized: yes` (2025-11-13);
- `oeis: ["A256519"]`; `tags: ["number theory"]`.

No tiene campo `forum`. Como comparación, 1072 y 1074 (también `open`) tienen `posts: 1` y `posts: 5`.

### 1.4 erdosproblemaday.com [P]

**`/problem/1073`.** Muestra "OPEN database updated 2025-10-05", "No proof or disproof is known, and it isn't known whether a finite computation could settle it." y "What the community database records, not our verdict. erdosproblems.com no longer shows statuses (why)." Indica Prize none y "Solution in Lean no". En «Attempts» hay un único intento: "WORKING REPORT BY THIS SITE · JUL 28, 2026", con la etiqueta PARTIAL.

**`/report/1073`.** Encabezado "ERDőS #1073 · PARTIAL", título "Erdős problem #1073 — wave 8c". El sitio dice: "Built and kept by Patrick White with Claude (Anthropic)". Contenido:

- **(3):** A(x) ≤ (1+o(1)) x/log log x. Prueba: sean L = log x, ℓ = log log x e y = ⌊L/(8ℓ)⌋. Todo u ∈ [√x, x) contado tiene un testigo n ≥ y, así que no tiene primos ≤ y. La inclusión–exclusión completa da "A(x) ≤ √x + x/log(y+1) + 2^y".
- **(6):** A(x) ≥ (1−o(1)) log x/(log log x)², con u_p = (p−1)!+1.
- **Tabla certificada** (convención u < X): A(10)=0; 10²: 1; 10³: 7; 10⁴: 28; 10⁵: 60; 10⁶: 131; 10⁷: 290; 10⁸: 719; …; 2·10⁸: 960 ("241 certified values in [10^8,2·10^8) beyond the range of the current OEIS b-file").
  - De los 960, 922 son semiprimos libres de cuadrados; "Exactly eight are nonsquarefree"; "All 960 have exactly one witness n."
  - SHA-256 del certificado: `5d32210f884e15884d55629db48eaf11bfded8a5ce88b41fd0e872a695f7a1bf`.
- **(7):** para primos p < q, pq cuenta si y solo si W(p) ∩ W(q) ≠ ∅, donde W(p) = {n : 1 ≤ n < p, n! ≡ −1 (mod p)}.
- **«Lema que falta» (8):** "#{(p,q): p<q, pq<x, ∃n<p with pq | n!+1} =? x^{o(1)}". Añade: "The full conjecture would imply (8), yet the literature located above gives no estimate of this strength. Bounds for how many distinct residues the factorial sequence occupies modulo one prime do not control the specified residue −1 simultaneously modulo p and q."
- **Sobre la fuente:** Hardy–Subbarao "exists and was read. Its Problem F on p. 557 is the source of this question. It gives 25,121,721 as examples but supplies no bou[nd]". Además: "OpenAlex's citation record for the 2002 paper showed only Guy's 2004 'Prime Numbers' chapter."
- **Veredicto:** "PARTIAL: Proved the elementary bound A(x)≤(1+o(1))x/log log x and exactly certified A(200000000)=960, including 241 values beyond the OEIS 10^8 table; the x^{o(1)} claim remains open at the cross-prime factorial-correlation step."

**`/submissions`.** Indica "Reader submissions · 556 received · 200 published". Ninguno de los 200 envíos publicados (fechas visibles: 14–20 de diciembre de 2026) es de #1073; tampoco de #1072 ni de #1074.

**`/board`.** #1073 figura como abierto, con un intento propio del sitio (clase CSS `g-open ours`).

### 1.5 mathmining.xyz [P]

La portada es un ranking en JavaScript construido con los veredictos de erdosproblemaday. Los datos incrustados contienen 424 envíos (11-10-2026 → 20-12-2026) sobre 186 problemas, y **ninguno es de #1073** (tampoco de #1072 ni de #1074). El número 1073 solo aparece en los mapas de metadatos: `"1073":"number theory"` y `"1073":"Composite factors of factorial plus 1"`.

### 1.6 Formal Conjectures (Google DeepMind) [P]

Fichero `FormalConjectures/ErdosProblems/1073.lean`, espacio de nombres `Erdos1073`:

```lean
noncomputable def A (x : ℕ) : ℝ := {u | u.Composite ∧ ∃ n, n ! + 1 ≡ 0 [MOD u] ∧ u < x}.ncard

/-- Is it true that $A(x) \le x^{o(1)}$? -/
@[category research open, question, AMS 11]
theorem erdos_1073 :
    ∃ (o : ℕ → ℝ), o =o[atTop] (1 : ℕ → ℝ) ∧ ∀ x, A x ≤ x ^ (o x) := by
  sorry
```

Se creó en el commit 7badce426a (13-11-2025, PR #1202). El último cambio es el 7db2ea3b91 (14-10-2026, "remove prop valued answer(...)s (#6762)"). Jain copia la definición del commit 7efc6d1b.

### 1.7 Otros trabajos públicos

- **Bhav Jain** (Zenodo y GitHub): véase §3.2. Su `STATUS_CHECK.md` (29-11-2026) concluye "the problem is open and not settled". [P]
- **lean-genius** (https://github.com/rjwalters/lean-genius, `src/data/proofs/erdos-1073/meta.json`) [P]:
  - metadatos: `status: axiomatized`, `badge: wip`, `erdosProblemStatus: open`, 0 sorries;
  - formaliza el enunciado y comprueba 25 | 4!+1, 121 | 5!+1, 169 | 12!+1 y 437 | 18!+1 con `native_decide`;
  - no tiene ningún resultado sobre A(x); el último commit en esa carpeta es del 23-09-2026.
- **DumbPrime** (primereboot.pages.dev/erdos/problem/1073) [P]: muestra "SOLVED" y "Last verified: January 19, 2026", pero el contenido es solo una copia del enunciado, sin solución ni referencia. [I] Es un artefacto del espejo; Jain llega a la misma conclusión.
- **Yi Yu (NYU)**, «Research notes, combinatorics (12 December 2026)», Zenodo 25015700. Según OpenAlex cita [HaSu02], pero sus ficheros son de acceso restringido. [N] Jain tampoco pudo leerlo.

### 1.8 Quién trabaja en el problema

[P] En erdosproblems.com no hay nadie marcado, y no hay envíos de lectores ni en erdosproblemaday ni en mathmining. El trabajo público reciente es:

- el informe propio de erdosproblemaday (julio de 2026);
- Jain (preprint y datos, diciembre de 2026);
- los editores de OEIS: Saif Ullah (b-file hasta 10^10, 7-8 de diciembre), Sumanik Singh (edición pendiente con recuentos hasta 10^13, 16 de diciembre) y Jason Yuen (retoques, 19 de diciembre);
- lean-genius (formalización del enunciado).

[I] Nadie ha hecho todavía un envío sobre #1073 en erdosproblemaday ni en mathmining, pero el contenido matemático evidente (la cota x/√(log x · log log x), la lista hasta 10^12 y la heurística 16+2√2) ya es público.

---

## 2. Hardy–Subbarao (2002) [P]

**Cita.** G. E. Hardy y M. V. Subbarao, «A Modified Problem of Pillai and Some Related Questions», *Amer. Math. Monthly* 109 (2002), no. 6 (junio–julio), 554–559. DOI 10.1080/00029890.2002.11919885; JSTOR 2695445; MR 1908010.

PDF: https://www.math.ualberta.ca/~subbarao/documents/2002_Pillai.pdf (SHA-256 `4fc0f7ff620e23239d530c29edac12b5943fb9f5f9021907c2ad082a358c1c8e`). Lo leí entero; los problemas de la p. 557 los comprobé sobre la imagen escaneada, porque el OCR de la página tiene errores.

**Qué definen y qué prueban**

- **Problema de Pillai** (Problema 1.1): "Is it true that every prime divisor of n!+1 is of the form 1 (mod n)?" Contraejemplo de Chowla: 14!+1 ≡ 18!+1 ≡ 0 (mod 23). El menor contraejemplo es 8!+1 ≡ 0 (mod 61) y (mod 661).
- **Primos de Pillai** (Def. 2.9): primos p tales que p | n!+1 para algún n con p ≢ 1 (mod n). Los diez primeros son 23, 29, 59, 61, 67, 71, 79, 83, 109 y 137. El **Teorema 2.1** prueba que hay infinitos (vía (10K+7)!).
- **Números EHS** (Def. 2.11): 8, 9, 13, 14, … [I] Por el contexto del Problema H, son los n tales que n!+1 tiene un factor primo q ≢ 1 (mod n). El **Teorema 2.12** prueba que el conjunto S es infinito.
- **Apéndice:** cartas de Erdős (1993) y tabla de la proporción de primos de Pillai (por ejemplo, 44987: 0.530053).

**Problemas abiertos (sección 3; transcripción literal de la p. 557)**

"SOME OPEN PROBLEMS. Of the following problems, those marked with an asterisk are original to Erdős. Others, except Problem H, were raised in discussions with him."

- "C. If g(p) denotes the number of integers n < p (p prime) for which n!+1 ≡ 0 mod p, is \overline{lim} g(p) = ∞? Perhaps g(p) → ∞ for almost all p."
- "D. For g(p) as in (C), the density of primes p for which g(p) = k probably exists for every k, and denoting this by e_k, Σ_{k=1}^∞ e_k = 1."
- "E\*. Are there many primes p for which n! (mod p) has p − 2 nonzero values? One example is p = 5."
- **"F\*. Let A(x) denote the number of composite numbers u < x for which n! + 1 ≡ 0 mod u. Examples of such numbers are 25, 121, 721. Is A(x) = o(x^ε)?"**
- "G. … We believe that there are infinitely many p for which f(p) = p − 1, but probably the number of such p ≤ x is o(x/log x). Erdős believed that f(p)/p → 0 for almost all p."
- "H. For any given prime p > 5, (p − 1)! + 1 is not of the form p^r, r > 1 [3]. Thus for all such p, (p − 1)! + 1 ≡ 0 (mod q) for some prime or primes q = q(p) > p. Are there infinitely many primes p for which there is a corresponding q satisfying q ≢ 1 (mod p − 1)? The first four examples … 17(61, 137, 139), 19(23, 29, 61, 67), 37(83, 739, 1483), 41(59, 277). Equivalently, are there infinitely many EHS numbers of the form p − 1, p being a prime? We believe that this is so and that the number of such primes ≤ x is O(x/log x)."

**Lo que no contiene.** Ninguna cota, ni superior ni inferior, para A(x), y ninguna heurística sobre su tamaño.

[I] Para A(x) ≥ 1, «A(x) = o(x^ε) para todo ε > 0» equivale a «A(x) ≤ x^{o(1)}». El asterisco del Problema F indica que es original de Erdős. Por otro lado, 721 = 7·103 = 6!+1.

---

## 3. Cotas conocidas para A(x)

### 3.1 Tabla

| Resultado | Fuente | Tipo | Verificación |
|---|---|---|---|
| A(x) ≤ (1+o(1)) x/log log x | erdosproblemaday, informe «wave 8c», 28-07-2026 | informe web con IA, sin revisión | [P] leído; [I] prueba elemental, revisada por encima |
| **A(x) ≪ x/√(log x · log log x)** | Jain 2026, Teorema 3.1 | preprint en Zenodo con IA, sin revisión | [P] leído; [I] revisé la estructura de la prueba, no cada desigualdad |
| A(x) ≥ π(log x/log log x) − 2 ≫ log x/(log log x)² | Jain 2026, Prop. 2.3 | ídem | [P] |
| A(x) ≥ (1−o(1)) log x/(log log x)² | erdosproblemaday | ídem | [P] |
| A(x) ~ (16+2√2)·√x/(log x)² (heurística) | Jain 2026, Conj. 5.2; edición pendiente de OEIS | heurística con datos | [P] |
| Cualquier cota con revisión por pares | — | — | no encontrada |

Búsquedas para la última fila: Crossref, OpenAlex (los trabajos que citan HaSu02 son solo Guy 2004, Yi Yu 2026 y Jain 2026), Semantic Scholar (solo Jain), la API de arXiv, Zenodo y un buscador web general.

### 3.2 Jain (2026), preprint en Zenodo [P]

**Cita.** Bhav Jain, «Composite divisors of n!+1: elementary bounds, a complete list up to 10^12, and a heuristic for Erdős Problem #1073», preprint, Zenodo. Publicado el 13-12-2026 y fechado el 12-12-2026. DOI 10.5281/zenodo.25141004 (concepto 10.5281/zenodo.25141003); licencia CC-BY-4.0.

- PDF: https://zenodo.org/api/records/25141004/files/erdos-1073-factorial.pdf/content (SHA-256 `5e73fb240906bf4481eba1f91a9d3f008955b9fc5814dff557e753466b627e02`; copia en `notes/raw/jain_zenodo_25141004/`).
- Código y datos: https://github.com/BhavJain07/open-problems-results, carpeta `results/erdos-1073` (archivado en doi:10.5281/zenodo.24763264).

**Del resumen (literal):** "We do not answer this question." … "A second, independently written program reproduces all but 39 of the terms; the run that would have covered the remaining range was stopped." … "This is evidence, not proof, that the answer to Erdős's question is no."

**Contenido**

- **Lema 2.1 y Cor. 2.2:** si u | n!+1, todo primo de u es > n; si además u es compuesto, n² < u.
- **Prop. 2.3:** A(x) ≥ π(log x/log log x) − 2.
- **Lema 2.4 (tipo Wilson):**
  - (a) k!(p−1−k)! ≡ (−1)^{k+1} (mod p);
  - (b) n = p−1 es solución;
  - (c) si n < p es impar y n! ≡ −1, también (p−1−n)! ≡ −1;
  - (d) si p ≡ 3 (mod 4), entonces ((p−1)/2)! ≡ ±1.

  Por Mordell (1961), para p > 3 el signo es −1 exactamente cuando h(−p) ≡ 1 (mod 4).
- **Teorema 3.1: "A(x) ≪ x/√(log x log log x)."** Prueba (resumida): se toma L = ½√(log x · log log x) y z = e^L.
  - (i) Si P⁻(u) > z, una criba superior (Brun o Selberg) da Φ(x,z) ≪ x/log z.
  - (ii) Si P⁻(u) ≤ z, el testigo cumple n < z. Entonces u es producto de a lo sumo K_n = ⌊log x/log(n+1)⌋ primos, elegidos entre los ≤ n factores primos > n de n!+1, así que hay como mucho C(n+K_n, n) posibilidades. Acotando en tres rangos de n, esta parte aporta e^L·x^{o(1)} + x·e^{−(1−o(1))L} = o(x/L).

  Conclusión: A(x) ≪ x/L.
- **Observación 3.2 (literal):** "Part (i) cannot give better than x/log x even with z = x^δ. The obstruction is the semiprimes pq with p ≍ [√]x, and according to Section 5 almost all of A(x) lives there. A power saving would need information on the joint solvability of n! ≡ −1 modulo p and modulo q with n < p. Results on congruences with n! modulo a single prime, such as those of [5, 6], do not supply this."
- **Introducción (literal):** "We found no upper bound for A(x) in the literature, but we expect the result to be folklore."
- **§4, cálculo:**
  - Método: incidencias (n, q) con q | n!+1, y después productos.
  - Lema 4.1 (completitud): si u ≤ X es compuesto, u | n!+1 y q | u, entonces q^{v_q(u)} ≤ X, y además o bien q ≤ √X y n < q, o bien √X < q ≤ X/2, v_q(u) = 1 y n ≤ X/q − 1. El coste es de unas (log 2 + o(1))·X multiplicaciones modulares.
  - Ejecución hasta 10^12: 83 min de reloj (7381 s de CPU) en un portátil Apple Silicon; 251.638 incidencias y 29.985 términos. El mayor es 999.971.163.463 = 38167 · 26199889, con n = 23153.
  - Un segundo programa independiente reproduce todo hasta 10^10 y, hasta 10^12, los 29.946 términos cuyos primos son todos < 3,55·10^8. Los otros 39 "rest on the first program alone".
- **Estructura hasta 10^12:**
  - 29.758 semiprimos pq;
  - 7 cuadrados de primo (5², 11², 13², 47², 71², 563² y 613², con testigos 4, 5, 12, 23, 7, 562 y 229);
  - 204 con tres primos distintos, 4 de la forma p²q, 11 con cuatro primos y 1 con cinco.

  Todos tienen un único testigo; en 12.682 casos (42,3 %), n = P⁻(u) − 1.
- **§5, heurística:**
  - El modelo ingenuo da E(x) ~ 8√x/(log x)², y los datos son unas 2,4 veces mayores.
  - Se corrige con tres familias deterministas: Wilson (n = p−1); semifactorial módulo p (n = (p−1)/2, p ≡ 3 mod 4); semifactorial módulo q (n = (q−1)/2, q ≡ 3 mod 4, q < 2p).
  - **Conjetura 5.2:** A(x) ~ C√x/(log x)² con C = 8(1+1+¼) + (2√2−2) = 16+2√2 ≈ 18,83. Literal: "In particular A(x) = x^{1/2+o(1)}, and the answer to Erdős's question is negative."
  - Las proporciones asintóticas de las familias (genérica, Wilson, (p−1)/2, (q−1)/2) son 8 : 8 : 2 : (2√2−2).
  - Dato: para 5 ≤ p ≤ 10^6, el número medio de n < p−1 con n! ≡ −1 (mod p) es 1,002 si p ≡ 1 (mod 4) y 1,497 si p ≡ 3 (mod 4).
- **Tabla 1** (columnas: A(x), A(x)(log x)²/√x, #{Ω = 2}, modelo de suma finita F(x), F/A):

  | x | A(x) | razón | #{Ω = 2} | F(x) | F/A |
  |---|---|---|---|---|---|
  | 10^8 | 719 | 24,40 | 689 | 720,0 | 1,001 |
  | 10^9 | 1837 | 24,95 | 1793 | 1771,4 | 0,964 |
  | 10^10 | 4562 | 24,19 | 4490 | 4443,8 | 0,974 |
  | 10^11 | 11602 | 23,54 | 11476 | 11371,8 | 0,980 |
  | 10^12 | 29985 | 22,89 | 29765 | 29643,9 | 0,989 |

  La convergencia es lenta: el modelo continuo da A(x)(log x)²/√x ≈ 22,8 en 10^12 y 19,2 en 10^100.
- **§6, Lean:** `Formal/Erdos/E1073.lean` (Lean 4.36.0, Mathlib v4.36.0), sin `sorry` ni `native_decide`. Prueba el Lema 2.1, n² < u, que A no está acotada y el Lema 2.4 (a), (c) y (d). No formaliza el Teorema 3.1 porque "needs a sieve bound Φ(x, z) ≪ x/log z that is not readily available in Mathlib".
- **§7 (literal):** "Erdős Problem #1073 remains open. Nothing proved here distinguishes x^{o(1)} from x^{1/2}." También: "We found no upper bound for A(x) in the literature and no statement of the √x/(log x)^2 heuristic. We could not consult the full text of [10] or of Guy's problem A2 [8], and either may contain remarks on the expected size of A(x)."
- **§8 (literal):** "The arguments, the programs and the first drafts of the text were produced by an AI system (Anthropic's Claude, Claude Opus models used through the Claude Code tool, November–December 2026) under the author's direction." El preprint no ha pasado revisión por pares.

**Erratas menores** [P][I]

- Las referencias [5] y [6] tienen cruzados los números de arXiv. Según la API de arXiv, math/0403422 es «Character Sums and Congruences with n!» (TAMS 2004) y math/0403424 es «Exponential Sums and Congruences with Factorials» (Crelle 2005).
- El `STATUS.md` del repositorio dice "A(x) ≫ log x / log log x", pero el artículo da log x/(log log x)². [I] Lo correcto es lo del artículo, porque π(log x/log log x) ≍ log x/(log log x)².

### 3.3 Informe de erdosproblemaday [P]

Véase 1.4. [I] Su prueba de (3) es la cota elemental de Legendre: los u ≥ √x tienen testigo n ≥ y ≍ log x/log log x, así que no tienen primos ≤ y. Jain sube el umbral de primos pequeños con una criba (Brun o Selberg) y trata aparte, con un conteo combinatorio, los u que tienen un primo pequeño.

### 3.4 Respuesta directa a la pregunta 3

- **¿Hay algo más fuerte que (1+o(1))·x/log log x?** Sí, pero solo en un preprint sin revisar: Jain, A(x) ≪ x/√(log x · log log x). [P]
- **¿A(x) = O(x/log x) o mejor?** No lo he encontrado en ninguna fuente. Jain (Obs. 3.2) explica por qué su método no puede bajar de x/log x. [P] para lo que dice Jain; [N] para la inexistencia, que una búsqueda no puede demostrar.
- **Artículos del propio Erdős:** Erdős–Stewart 1976 (véase §5.2) trata los factores primos de n!+1 y no menciona A(x) [P]. El problema A2 de Guy (UPINT, 3.ª ed., 2004) no lo he podido leer [N].

---

## 4. Factoriales módulo p

**Notación.**

- F(a,H,N) = #{H+1 ≤ n ≤ H+N : n! ≡ a (mod p)}.
- g(p) = t(p) = #{1 ≤ n < p : n! ≡ −1 (mod p)}. Para n ≥ p, n!+1 ≡ 1, así que da igual contar n ≥ 1 o 1 ≤ n < p.
- V(p) = |{n! mod p : 1 ≤ n < p}|.

### 4.1 Número de soluciones de n! ≡ a (mod p) (fibras)

| Resultado | Enunciado | Fuente | Verif. |
|---|---|---|---|
| Stewart, tesis (Cambridge, 1976), Th. 7.5 | t(p) < (m+1)(m+2)/2 con m = (3p)^{1/3}; es decir, t(p) ≲ 1,04·p^{2/3}. Stewart 2004 lo cita así: "For any prime p let t(p) denote the number of positive integers k for which p \| k!+1. In [9, Theorem 7.5] we noted that t(p) < (m+1)(m+2)/2 where m = (3p)^{1/3}." Argumento: si p \| n!+1 y p \| (n+s)!+1, entonces (x+s)···(x+1) ≡ 1 tiene a n como raíz, y por Lagrange hay como mucho s raíces. | Stewart 2004 | cita [P]; tesis [S] |
| **Garaev–Luca–Shparlinski 2004, Th. 12** | "Let F(a,H,N) … be the number of solutions of the congruence n! ≡ a (mod p), H+1 ≤ n ≤ H+N. Theorem 12. Let H and N be integers with 0 ≤ H < H+N < p. Then following bound holds: max_{a∈F_p^*} F(a,H,N) ≪ N^{2/3}." La prueba separa los n aislados de los que tienen otra solución a distancia ≤ K, y toma K = ⌊N^{1/3}⌋. | *Trans. Amer. Math. Soc.* 356 (2004), no. 12, 5089–5102; DOI 10.1090/S0002-9947-04-03612-8; arXiv math/0403422 | [P] |
| GLS 2004, observaciones finales | "our Theorem 12 gives a nontrivial upper bound on F(a,H,N), but we conjecture that this result is far from being sharp." | ídem | [P] |
| Luca–Shparlinski 2005 | #{n ∈ J : p \| n!+f(n)} ≤ C₀\|J\|^{2/3} para todo intervalo J ⊂ [1,p) con \|J\| ≥ 1. Lai lo cita como Lema 4; Stewart 2004, como Lema 2 ([I] quizá de la versión preprint). | «Prime divisors of shifted factorials», *Bull. London Math. Soc.* 37 (2005), no. 6, 809–817; DOI 10.1112/S0024609305004923 | [S] (vía Lai, Lema 2.2, y Stewart 2004, Lema 3) |
| Stewart 2004, Lema 3 | Literal: "There exists a positive number c such that if p is a prime number and I is an interval of the positive real numbers of length ℓ with ℓ ≥ 1 then the number of integers k in I for which p divides k! + 1 is at most cℓ^{2/3}." | *Publ. Math. Debrecen* 65 (2004), no. 3-4, 461–480 | [P] |
| Lai, Lema 2.2 | Literal: "for any prime number p and any interval J ⊂ [1,p) with length \|J\| ≥ 1, it holds that #{n ∈ N : n ∈ J, p \| (n!+f(n))} ≤ C0\|J\|^{2/3}. Proof. See Lemma 4 of [LS05a]." | *Bull. Aust. Math. Soc.* 113 (2026), véase §5.2 | [P] |
| Klurman–Munsch (arXiv), Lema 2.4 | Para P ∈ Z[x], la congruencia (n!)² ≡ P(n) (mod p) tiene ≪ N^{3/4} soluciones con H ≤ n ≤ H+N. | arXiv 1505.01198 | [P] |

**Colisiones y sumas** (GLS 2004) [P]:

- Teorema 6: I_ℓ(H,N) ≪ N^{2ℓ−1+2^{−ℓ}}. Para ℓ = 1, I_1(H,N) ≪ N^{3/2}; [I] I_1 cuenta los pares (n,m) con n! ≡ m!.
- Teorema 1: max |T(χ,f,H,N)| ≪ N^{3/4} p^{1/8} (log p)^{1/4}, para sumas de caracteres de n! torcidas por e(f(n)).

**Resultados en media sobre p para g(p).** No he encontrado ninguno. Los problemas C y D de Hardy–Subbarao (lim sup g(p) = ∞ y la distribución de g(p)) siguen abiertos en todo lo consultado. [N] para la inexistencia.

**Heurísticas y datos sobre g(p)**

- **Beeren–Harvey–Trudgian**, «An incomplete variant of Wilson's congruence», arXiv:1310.2691 (10-10-2013). arXiv no da referencia de revista y Crossref no encontró publicación [N]. [P]:
  - Estudian las soluciones no triviales de (p−1)···(p−r) ≡ −1 (mod p), con datos hasta p < 10^8.
  - Conjetura 1: para p ≡ 3 (mod 4), la proporción de p con ((p−1)/2)! ≡ 1 tiende a ½.
  - Conjetura 2: "The proportion of primes for which (1) has no nontrivial solutions is (3/4)e^{−3/4} ≈ 0.3542749."
  - Literal: "yet another cautionary tale about the dangers of heuristic probabilistic reasoning in number theory".
  - [I] Como (p−1)···(p−r) ≡ −1/(p−1−r)!, sus soluciones son las n = p−1−r con n! ≡ +1. Por la reflexión de Wilson (n ↦ p−1−n conserva la paridad), las soluciones **pares** de n! ≡ −1 se corresponden con las soluciones **pares** de m! ≡ +1, así que este trabajo está ligado directamente a g(p). *(Corregido el 21-12-2026: la primera versión de esta nota decía «impares», lo que es falso; lo detectó la revisión 2, `notes/review_proof_2.md`, problema 1.)*
  - Consecuencia: su modelo (conjeturas 1–3, con Pois(1/4), Pois(1/2) y el término Bernoulli(1/2) del índice central) es exactamente la ley que proponemos para g(p) − 1; `proof.md` §4.3 lo presenta como el modelo de BHT trasladado a g(p) (observación 4.3).
- **OEIS A238532** (número de soluciones de k! ≡ −1 (mod n) para n general) [P]: "Values 1..9 occur for the first time at n = 2, 7, 23, 59, 227, 401, 71, 3643, 62939".
- **Jain:** las medias 1,002 y 1,497 citadas en §3.2. [P]

### 4.2 Número de valores distintos, V(p), y versiones en intervalos

| Resultado | Enunciado | Fuente | Verif. |
|---|---|---|---|
| Trivial | V₁(H,N) ≥ (N−1)^{1/2}, porque n = n!/(n−1)! | GLS 2004 | [P] |
| Rokowska–Schinzel 1960 | Según GLS: si 2!, 3!, …, (p−1)! son distintos mod p, "the missing residue must be that of −((p − 1)/2)!, that p ≡ 5 (mod 8), and that no such p exists in the interval [7, 1000]" | *Elem. Math.* 15 (1960) 84–85 | [S] (cita [P] en GLS) |
| Trudgian 2014 | Comprobación hasta 10^9 de que no hay p > 5 con V(p) = p−2 (pregunta de Erdős; Problema E de HaSu) | *Integers* 14 (2014) A63 | [S] (vía Klurman–Munsch) |
| Cobeli–Vâjâitu–Zaharescu 2000 | Modelo de permutaciones aleatorias, que apoya V(p) ~ (1−1/e)p (conjetura recogida en Guy, F11) | «The sequence n! (mod p)», *J. Ramanujan Math. Soc.* 15 (2000), no. 2, 135–154 | [S] (no consultado) |
| Chen–Dai 2006 | Citado por Klurman–Munsch a propósito de la constante √(3/2) | *Integers* 6 (2006) A21 | [S] |
| García 2007 | V(p) > c√p para todo c < √(41/24) | *Bol. Soc. Mat. Mexicana* 13 (2007) 1–6 | [S] (vía GH y GSSV) |
| Klurman–Munsch (arXiv) | Al menos √(3N/2) valores para H ≤ n ≤ H+N, si N ≫ p^{1/4+ε} | arXiv 1505.01198 | [P] |
| Garaev–Hernández 2017 | Para p^{1/2+ε} < N < 0,1p, \|A(L,N)·A(L,N)\| > c₀ N log(p/N); por tanto \|A(L,N)\| > c₀(N log(p/N))^{1/2} | «A note on n! modulo p», *Monatsh. Math.* 182 (2017) 23–31; DOI 10.1007/s00605-015-0867-8; arXiv 1505.05912 | [P] |
| **Grebennikov–Sagdeev–Semchankau–Vasilevskii 2024** | "\|A(p)\| > (√2 + o(1))√p"; \|A(p)A(p)\| > p + O(p^{13/14}(log p)^{4/7}); en intervalos con N ≫ p^{7/8} log p hay ≥ (1+o(1))√p valores; representaciones con 7 factoriales y n_i = O(p^{6/7+ε}) | «On the sequence n! mod p», *Rev. Mat. Iberoam.* 40 (2024), no. 2, 637–648; DOI 10.4171/RMI/1422; arXiv 2204.01153 (v3) | [P] |
| **Hu 2026** | "We prove \|A_p\| ≫ p^{8/15}, improving the general lower bound (√2−o(1))p^{1/2}". Usa la identidad (n+2)! = (n+1)! + ((n+1)!)²/n! y el teorema de incidencias de Stevens–de Zeeuw. No trata las fibras. | «Factorial residues modulo a prime: beyond the square-root bound», arXiv 2608.01781 (3-8-2026); preprint, declara uso de IA | [P] |
| Klurman–Munsch 2017 | (1/π(x)) Σ_{p≤x} (p − V(p)) ≫ log log x/log log log x; bajo GRH, ≫ x^{1/4}/log x, e infinitos p con p − V(p) ≫ p^{1/4}/log p | «Distribution of factorials modulo p», *J. Théor. Nombres Bordeaux* 29 (2017), no. 1, 169–177; DOI 10.5802/jtnb.974 | [P] |
| Banks–Luca–Shparlinski–Stichtenoth 2005 | Infinitos p con p − V(p) ≫ log log p/log log log p | *Turkish J. Math.* 29 (2005) 169–174 | [S] |
| Garaev–Pardo 2025 | Todo λ se escribe como m!n! + Σ_{i≤47} n_i! con máximo ≪ p^{1300/1301}; y "if N<p^{3/5}, then #{m!n! (mod p); 1≤m,n≤N} ≫ N^{1−o(1)}" | «Additive congruences with factorials modulo a prime», arXiv 2508.12127 | [P] (resumen) |
| GLS 2005 | Sumas exponenciales y congruencias aditivas con factoriales | «Exponential sums and congruences with factorials», *J. Reine Angew. Math.* 584 (2005) 29–44; arXiv math/0403424 | [P] |
| Otros | Lev, *European J. Combin.* 27 (2006) 635–643; Broughan–Barnett, *J. Ramanujan Math. Soc.* 24 (2009) 277–284; Luca–Stănică, «Products of factorials modulo p», arXiv math/0109058 (solo resumen) | — | [S] |

Consultado y descartado: Cilleruelo–Garaev, arXiv 1404.5070 (*Math. Proc. Cambridge Philos. Soc.*, DOI 10.1017/S0305004115000808). Trata x^n ≡ λ y x^{f(x)} ≡ 1, no factoriales.

### 4.3 Relevancia para #1073 [I]

Lo que domina A(x) son los pares p < q con W(p) ∩ W(q) ≠ ∅ (ecuación (7) de erdosproblemaday y Observación 3.2 de Jain). Todos los resultados de §4.1 y §4.2 se refieren a un solo primo: acotan |W(p)| ≤ C·p^{2/3}, o el tamaño del conjunto de valores, pero no dicen nada de que n! ≡ −1 se cumpla a la vez módulo dos primos. Ninguna de las fuentes encontradas aborda esa correlación.

---

## 5. Problemas relacionados

### 5.1 Pares p < q con q | (p−1)!+1

- Problema H de Hardy–Subbarao (citado en §2). [P]
- La «familia Wilson» de Jain. [C] En mis recuentos, 12.565 de los 29.985 términos ≤ 10^12 (41,9 %) son semiprimos pq con testigo n = p−1.
- Edición pendiente de OEIS (Singh) [P]: "Below 10^13, 78370 of the 78773 terms are products of two distinct primes, squarefree semiprimes, and 33138 of those arise this way". «This way» remite a q | (p−1)!+1.
- No he encontrado ningún trabajo que cuente estos pares. [N]

### 5.2 Factores primos de n!+1 (y de n!−1)

- **Erdős–Stewart 1976** [P]. P. Erdős y C. L. Stewart, «On the greatest and least prime factors of n!+1», *J. London Math. Soc.* (2) 13 (1976), no. 3, 513–519 (PDF del archivo de Erdős en renyi.hu; SHA-256 `fe38ce84006e7f7627bf4ff087c93d0ed7f2dadaf0848ec766d2ec85fd62a697`).
  - Th. 1: p(n!+1) > n + (1−o(1)) log n/log log n si n+1 no es primo; para casi todo n, p(n!+1) > n + ε(n)·n^{1/2}.
  - Th. 2: P(n!+1) > n + (1−o(1)) log n/log log n, y lim sup P(n!+1)/n > 2+δ.
  - Literal: "the possibility that infinitely often n! + 1 is composed solely of the two smallest primes exceeding n" (que no pueden excluir) y "We would guess, of course, that both n! + 1 and p1···pn + 1 are composite for almost all values of n".
  - Los resultados valen también para n!−1.
  - Usan la misma reflexión de Wilson: (p−i−1)!·i! ≡ (−1)^{i+1} (mod p), con 0 < i < p−1 (fórmula (5); la reconstruyo a partir de un OCR defectuoso).
- **Stewart 2004** [P]. C. L. Stewart, «On the greatest and least prime factors of n!+1, II», *Publ. Math. Debrecen* 65 (2004), no. 3-4, 461–480 (PDF de la Universidad de Waterloo; SHA-256 `e558b89a99aa1169ebd6eb960e056501bdbd4c0e7166afb02970fef193a9153e`). Th. 1: "There are infinitely many odd integers n for which p(n! + 1) < ((√145 − 1)/8 + ε) n." Según Lai [S], además lim sup P(n!+1)/n ≥ 11/2.
- **Murty–Wong 2002** [S, vía Lai]: bajo la conjetura abc, P(n!+1) > (1+o(1))·n log n.
- **Luca–Shparlinski 2005** [S]: lim sup P(n!+f(n))/n ≥ 5/2 y P(n!+1) > n + (1/4+o(1))·log n.
- **Lai** [P]. Li Lai, «On the largest prime divisor of n!+1», *Bull. Aust. Math. Soc.* 113 (2026), no. 3, 390–403; DOI 10.1017/S0004972725100543 (en línea desde el 3-11-2025); arXiv:2103.14894 (marzo de 2021). Th. 1.1: lim sup P(n!+f(n))/n ≥ 1 + 9 log 2 ≈ 7,238, con una versión de densidad inferior positiva.
- Tablas de factores: OEIS A051301 (menor factor primo de n!+1) y A002583 (mayor). Solo como referencia; no comprobé su contenido. [N]

### 5.3 Primos de Pillai y números EHS

- Teoremas 2.1 y 2.12 de Hardy–Subbarao (§2). [P]
- erdosproblems #1074 (densidades): `open` en teorth, con 5 mensajes en el foro. [P]
- Informe de erdosproblemaday sobre #1074 [P]: 21.969 primos de Pillai ≤ 500.000 (proporción 0,5289). Cita el Lema 2.2 de Lai y Erdős–Stewart.
- OEIS [P]:
  - A063980 (primos de Pillai; b-file de 10.000 términos; comentario sobre la cota «tetracional» que sale de la prueba de H–S);
  - A399205 (primos de Pillai < 2^n);
  - A400957, «Pillai composite numbers» (10-10-2026): subsucesión de A256519, con b-file de 719 términos;
  - A064164 (EHS): solo como referencia.

### 5.4 Primos de Wilson

- **Costa–Gerbicz–Harvey**, «A search for Wilson primes», *Math. Comp.* 83 (2014), no. 290, 3071–3091; DOI 10.1090/S0025-5718-2014-02800-7; arXiv 1209.3436 [P, resumen]: "We report on a search for Wilson primes up to 2 * 10^13". Solo se conocen 5, 13 y 563.
- No he encontrado ninguna búsqueda exhaustiva posterior (API de arXiv y buscador web). [N] Jain cita el mismo límite.
- Conexión [P][C]: p² ∈ A256519 con testigo n = p−1 si y solo si p es primo de Wilson. Hasta 10^12 hay 7 cuadrados: 5², 11², 13², 47², 71², 563² y 613². De ellos, 5, 13 y 563 entran como primos de Wilson (n = p−1); 47² entra con n = 23 = (47−1)/2.

---

## 6. OEIS A256519 [P]

### 6.1 Entrada (revisión #21, 08-12-2026)

Descargada en los formatos `fmt=text` y `fmt=json`; véase el Apéndice A.

- **%N:** "Composites c for which an integer 1 < k < c exists such that (c-k)! == -1 (mod c)."
- **%C:** "The 1 < k part of the condition in the definition is implied by Wilson's theorem."
- **%H:** "Saif Ullah, Table of n, a(n) for n = 1..4562 (first 719 terms from Charles R Greathouse IV)".
- **%e:** c = 25 con k = 21 (4! = 24 ≡ −1 mod 25).
- **%o:** programa PARI con `forcomposite` y el de Greathouse (02-04-2015):
  `is(n)=if(isprime(n), return(0)); my(m=Mod(6,n)); for(k=4,n,m*=k; if(m==-1, return(1));if(gcd(m,n)!=1,return(0)))`
- **Palabras clave:** nonn, changed. **Autor:** Felix Fröhlich, 01-04-2015. Los términos a(25)–a(36) son de Greathouse.
- **DATA:** 25, 121, 169, 437, 551, 667, 721, 1037, 1159, 1273, 1349, 1403, 1541, 1769, 1943, 2209, 2329, 2363, 2419, 3071, 3713, 4087, 5041, 5111, 7313, 8357, 8479, 9017, 11357, 11983, 12673, 16117, 16343, 19043, 19099, 19879.
- **Equivalencia** [I]: si u | n!+1, entonces n < lpf(u) ≤ u. Por tanto, u | n!+1 ⟺ (u−k)! ≡ −1 (mod u) con k = u−n. Para u compuesto, k = 1 es imposible por Wilson, y n = 0 no sirve porque 0!+1 = 2. Así, A256519 es exactamente el conjunto de Erdős, y A(x) = #{términos < x}.
- **Sucesiones que remiten a A256519:** A238532 y A400957.

### 6.2 Historial [P]

- Greathouse: b-file hasta 10^8 (719 términos), abril de 2015.
- Saif Ullah, 07-12-2026 (aprobado el 08-12-2026): "Computed all terms up to 10^10 by tracking n! mod q for primes q and combining the resulting prime factors to obtain composite divisors. A brute-force check through 2*10^8 agreed, and two machines produced identical results. The first 719 terms match the existing b-file."
- La página de una revisión concreta (`history/view?v=…`) pide iniciar sesión, así que no la abrí; usé `/history` y `/draft`.

### 6.3 Ediciones pendientes (borrador, NO aprobadas) [P]

Fuente: https://oeis.org/draft/A256519, consultada el 21-12-2026.

- **Sumanik Singh, 16-12-2026:**
  - Recuentos de términos < 10^k para k = 1, …, 13: 0, 1, 7, 28, 60, 131, 290, 719, 1837, 4562, 11602, 29985, 78773.
  - "Below 10^13, 78370 of the 78773 terms are products of two distinct primes, squarefree semiprimes, and 33138 of those arise this way".
  - "Conjecture (heuristic): the number of terms below x is asymptotic to (16+2*sqrt(2))*sqrt(x)/log(x)^2. A random model that takes Wilson's theorem and the congruence ((p-1)/2)! == +-1 (mod p) for p == 3 (mod 4) into account predicted 78576 squarefree semiprime terms below 10^13 (observed: 78370)."
  - Nuevo b-file `b256519_3.txt` (n = 1, …, 10000).
- **Revisores:** Michel Marcus y Andrew Howroyd ("Rather don't list sequences inside sequences").
- **Jason Yuen, 19-12-2026:** retoques. El %H propuesto es "Sumanik Singh, Table of n, a(n) for n = 1..10000 (first 4562 terms 1..719 from Charles R Greathouse IV, terms 720..4562 from Saif Ullah)".
- **Procedencia** [P][C]: el b-file del borrador es idéntico byte a byte a `results/erdos-1073/data/b256519.txt` del repositorio de Jain (mismo SHA-1 de blob git, `d77af0e01eea75a699fcf43bbfac0e171208cf8c`, y 161.259 bytes). El último commit del repositorio en esa carpeta es del 13-12-2026; la edición de OEIS, del 16-12-2026. [I] La edición pendiente reutiliza los datos de Jain hasta 10^12 (los recuentos coinciden exactamente) y añade el recuento hasta 10^13, que no he podido verificar.

### 6.4 b-files y comprobaciones [C]

| Fichero | Términos | Mayor término | Situación |
|---|---|---|---|
| `notes/raw/b256519.txt` (publicado, rev. #21) | 4562 | 9.999.407.239 | aprobado |
| `notes/raw/b256519_3.txt` (borrador) | 10.000 | 70.028.999.837 | pendiente |
| `notes/raw/jain_github_erdos-1073/a256519_upto_1e12.txt` y `u_1e12.txt` | 29.985 | 999.971.163.463 | GitHub (Jain) |

**Comprobaciones hechas** (scripts en el scratchpad; no se dejó código en el proyecto):

1. **Formato.** En los tres ficheros, los índices son consecutivos y los valores, estrictamente crecientes. `u_1e12.txt` contiene el mismo conjunto que `a256519_upto_1e12.txt`.
2. **Coincidencia.**
   - Jain = b-file publicado por debajo de 10^10: los mismos 4562 términos.
   - Jain = borrador hasta 70.028.999.837: los mismos 10.000 términos.
   - Los 4562 primeros términos del borrador = b-file publicado.
   - También coinciden con el informe de erdosproblemaday: recuentos hasta 2·10^8, y los primeros y últimos 20 términos de [10^8, 2·10^8).
3. **Solidez** (no completitud). Para cada término comprobé que es compuesto y busqué todos los n < lpf(u) con u | n!+1. En todos los casos hay **exactamente un** testigo:
   - b-file publicado: 4562 términos, testigo máximo 96.796 (Python, 8,7 s);
   - borrador: 10.000 términos, testigo máximo 262.746 (Python, 49 s);
   - lista de Jain hasta 10^12: 29.985 términos, testigo máximo 995.118 (C, 4 procesos, 9 s). El testigo que declara Jain coincide siempre con el único encontrado.

   Los máximos por rango calculados sobre los pares de Jain (96.796 por debajo de 10^10 y 262.746 hasta 7·10^10) coinciden con los obtenidos de forma independiente a partir de los b-files.
4. **Completitud.** No la verifiqué de forma independiente (que no falte ningún término). Se apoya en la coincidencia entre cálculos distintos: Greathouse (hasta 10^8), erdosproblemaday (hasta 2·10^8), Saif Ullah (hasta 10^10, con fuerza bruta hasta 2·10^8) y los dos programas de Jain (hasta 10^12, salvo los 39 términos citados).

**Recuentos y razón A(x)(log x)²/√x** [C], con la convención u < x:

| x | A(x) | A(x)(log x)²/√x | Fuente |
|---|---|---|---|
| 10 | 0 | — | b-files |
| 10² | 1 | — | |
| 10³ | 7 | — | |
| 10⁴ | 28 | 23,75 | |
| 10⁵ | 60 | 25,15 | |
| 10⁶ | 131 | 25,00 | |
| 10⁷ | 290 | 23,82 | |
| 10⁸ | 719 | 24,40 | |
| 2·10⁸ | 960 | 24,80 | |
| 5·10⁸ | 1377 | 24,71 | |
| 10⁹ | 1837 | 24,95 | |
| 2·10⁹ | 2402 | 24,63 | |
| 5·10⁹ | 3465 | 24,44 | |
| 10¹⁰ | 4562 | 24,19 | publicado = Jain |
| 2·10¹⁰ | 5926 | 23,57 | borrador = Jain |
| 5·10¹⁰ | 8696 | 23,60 | borrador = Jain |
| 10¹¹ | 11602 | 23,54 | Jain |
| 10¹² | 29985 | 22,89 | Jain |
| 10¹³ | 78773 | ≈ 22,32 | solo la edición pendiente (no verificado) |

Como referencia, (16+2√2)·√x/(log x)² vale 9281 en 10^11 y 24662 en 10^12.

**Estructura (factorización por división de prueba)** [C]:

| x | Total | pq | p² | p²q | pqr | 4 primos | 5 primos | n = lpf−1 |
|---|---|---|---|---|---|---|---|---|
| 10⁸ | 719 | 682 | 7 | 1 | 22 | 6 | 1 | 333 (46,3 %) |
| 2·10⁸ | 960 | 922 | 7 | 1 | 23 | 6 | 1 | 436 (45,4 %) |
| 10¹⁰ | 4562 | 4483 | 7 | 2 | 62 | 7 | 1 | 1960 (43,0 %) |
| 10¹² | 29985 | 29758 | 7 | 4 | 204 | 11 | 1 | 12682 (42,3 %) |

**Familias de testigos** (porcentaje sobre el total de términos; las tres familias especiales solo se cuentan en semiprimos pq con p < q) [C]:

| x | Genérico | n = p−1 | n = (p−1)/2, p ≡ 3 (4) | n = (q−1)/2, q ≡ 3 (4) | u ≠ pq |
|---|---|---|---|---|---|
| 10⁸ | 38,1 % | 43,3 % | 9,7 % | 3,8 % | 5,1 % |
| 2·10⁸ | 39,4 % | 43,0 % | 9,5 % | 4,2 % | 4,0 % |
| 10¹⁰ | 41,6 % | 42,0 % | 10,3 % | 4,4 % | 1,7 % |
| 10¹² | 42,7 % | 41,9 % | 10,4 % | 4,3 % | 0,8 % |
| Modelo de Jain (x → ∞) | 42,5 % | 42,5 % | 10,6 % | 4,4 % | 0 % |

No hay solapamientos entre familias. Las filas 10^10 y 10^12 reproducen exactamente la Tabla 2 de Jain; las de 10^8 y 2·10^8 son nuevas en este informe. Con 2·10^8, los 8 términos no libres de cuadrados (7 p² + 1 p²q) coinciden con los de erdosproblemaday.

### 6.5 Lista de términos menores que 10^8

Los 719 términos están en el Apéndice D, generados a partir de `notes/raw/b256519.txt`.

---

## 7. Implicaciones para el proyecto [I]

- **Objetivo 1** (cota x/√(log x · log log x) con corte en L = exp(√(c · log x · log log x)) y el truco de Rankin): coincide en forma y en exponente con el Teorema 3.1 de Jain, que usa z = exp(½√(log x · log log x)), criba de Brun o Selberg y un conteo combinatorio de los u con un primo pequeño. Presentarlo como nuevo sería incorrecto. Para aportar algo habría que citar a Jain y además:
  - ofrecer una versión explícita o autocontenida (constantes, una prueba sin criba vía Rankin o una formalización en Lean); o bien
  - romper la barrera x/log x, que según Jain exige información conjunta módulo p y módulo q (el «lema que falta» (8) de erdosproblemaday).
- **Objetivo 2** (cálculo ≥ 10^11): ya existe una lista pública hasta 10^12, cuya solidez he verificado, y recuentos hasta 10^13 pendientes en OEIS. Un cálculo nuevo tendría que superar 10^13 o servir como verificación independiente: de los 39 términos de Jain con un primo ≥ 3,55·10^8 que solo vio un programa, de la completitud en (10^10, 10^12] y de la cifra 78.773 para 10^13.
- **Objetivo 3** (heurística con constante explícita): la constante 16+2√2 ya está publicada (Jain y edición pendiente de OEIS). Aportes posibles:
  - términos de corrección de segundo orden, porque la razón observada baja despacio (24,4 en 10^8 → 22,9 en 10^12 → ≈ 22,3 en 10^13, frente a 18,83 asintótico);
  - justificar las medias de g(p) (1,002 y 1,497);
  - conectarlo con las conjeturas de Beeren–Harvey–Trudgian.

  El rango 23,7–25,2 que cita el planteamiento del proyecto vale para 10^4 ≤ x ≤ 2·10^8. Con datos hasta 10^12 la razón cae a 22,9, en línea con la convergencia lenta que predice Jain.
- **Objetivo 4** (Lean): Formal Conjectures tiene el enunciado, y Jain formaliza los lemas elementales y que A no está acotada. Ni la cota de Jain ni la de erdosproblemaday están formalizadas. La de erdosproblemaday solo usa inclusión–exclusión y probablemente sea más fácil de formalizar.
- **Canales:** erdosproblems.com no acepta comentarios ni *proof claims* desde el 6-10-2026. erdosproblemaday acepta envíos (556 recibidos, 200 publicados) y mathmining los recoge; ninguno de los dos tiene todavía envíos sobre #1073.

---

## Apéndice A. Ficheros guardados en `notes/raw/`

Todos descargados el 21-12-2026.

| Fichero | Origen | SHA-256 |
|---|---|---|
| `b256519.txt` | https://oeis.org/A256519/b256519.txt (b-file publicado, rev. #21; 4562 términos) | `6728b12007662cfa6232e7c93d11dcacf526a496e30dcae8b76c82ea2e92881f` |
| `A256519_entry.txt` | Entrada A256519 en OEIS, `fmt=text` | `e41d67845dca7687442ffdf2f7c43984540329a03a77967ebb740168136c1d7d` |
| `A256519_entry.json` | Entrada A256519 en OEIS, `fmt=json` | `a775ebf5e7dc43bacdf26ba865d8189a0f2a0c749e754bdb06719ce7115d9c69` |
| `b256519_3.txt` | https://oeis.org/A256519/b256519_3.txt (**borrador no aprobado**, 10.000 términos; idéntico a `data/b256519.txt` de Jain) | `1822812e06f0f1d48e1271074fedc7c32458bafadd414b4cc7ef0cdd2bd53a8f` |
| `jain_github_erdos-1073/a256519_upto_1e12.txt` | https://raw.githubusercontent.com/BhavJain07/open-problems-results/main/results/erdos-1073/data/a256519_upto_1e12.txt (b-file de 29.985 términos) | `565bfaf3b0d9557b89755392992be4395a4295e965c76aa3528602e4f2dc8235` |
| `jain_github_erdos-1073/u_1e12.txt` | …/results/erdos-1073/data/u_1e12.txt (pares «u n», con el testigo n) | `2c8ccdcf7fc248f08dd45b47b1bd58d76d6f2258cfb5c7625a048e181a05f320` |
| `jain_zenodo_25141004/erdos-1073-factorial.pdf` | Zenodo, registro 25141004 (CC-BY-4.0) | `5e73fb240906bf4481eba1f91a9d3f008955b9fc5814dff557e753466b627e02` |

La licencia del repositorio de Jain en GitHub es `NOASSERTION`: GitHub no detecta ninguna. Las listas se guardan solo para verificación local.

## Apéndice B. Fuentes primarias leídas (PDF no copiados al proyecto)

| Fuente | URL o identificador | SHA-256 del PDF |
|---|---|---|
| Hardy–Subbarao 2002 | math.ualberta.ca/~subbarao/documents/2002_Pillai.pdf | `4fc0f7ff620e23239d530c29edac12b5943fb9f5f9021907c2ad082a358c1c8e` |
| Erdős–Stewart 1976 | PDF en renyi.hu | `fe38ce84006e7f7627bf4ff087c93d0ed7f2dadaf0848ec766d2ec85fd62a697` |
| Stewart 2004 | PDF de la Universidad de Waterloo | `e558b89a99aa1169ebd6eb960e056501bdbd4c0e7166afb02970fef193a9153e` |
| GLS 2004 | arXiv math/0403422 | `8885a3c475e6d7e96d3cdc2327f4e0a37144940149f66723c36c1d32724012c2` |
| GLS 2005 | arXiv math/0403424 | `dbed0092b131aced8dc15db9ec1b4f2bd99bd7ec6dbf7536f5c629e76171fc15` |
| Lai | arXiv 2103.14894 | `0f2e7f04744f6d0ce9163953976b5c2fb7d650bc086bf4294aa62704c9004ec9` |
| Klurman–Munsch | arXiv 1505.01198 / JTNB | `5a094b7678164a9704dddf0120b4f9eff5d6f79676df4fb450586e9f27c0d6e8` / `f664bc0b4939d48016292aad5c56c7d0b00f46c638edb08df7d7b2ec6ac5b796` |
| Garaev–Hernández | arXiv 1505.05912 | `9fdfee2ea672c4a282499a2feb811272599fa630476282087e9ccc2abe7dcf52` |
| GSSV | arXiv 2204.01153v3 | `d321181b3e3cb30b98171f0575304aada4957a690c5e089a1ecc63f7ef9e258a` |
| Hu | arXiv 2608.01781 | `eee583ced613eb9b62484920c91167a88f5a77badf60cde9b3e07f583d32c42b` |
| Beeren–Harvey–Trudgian | arXiv 1310.2691 | `d697788c875f74b7f1018e4fe5dd28d39abca1fe1176f43b3cd8f84ad8333c28` |
| Cilleruelo–Garaev (descartado) | arXiv 1404.5070 | `b0026b388e75a689454d7e897084af7bbe9626376b9f9ab268817acce7bf4ae7` |

Páginas web leídas: erdosproblems.com (`/1073`, foro, historial, LaTeX, bibliografía y los problemas #1, #1072, #1074 y #1095); la entrada del blog de Tao del 6-10-2026; `problems.yaml` de teorth; erdosproblemaday (`/problem/1073`, `/report/1072`, `/report/1073`, `/report/1074`, `/submissions`, `/board`, `/progress`, `/about` y `/guide`); la portada de mathmining.xyz; el fichero Lean de Formal Conjectures y sus commits; OEIS (A256519 con su historial y borrador, A063980, A071710, A238532, A398413, A399205 y A400957); la API de GitHub (repositorios de Jain y de lean-genius); OpenAlex, Semantic Scholar, Crossref, la API de arXiv y Zenodo.

## Apéndice C. No verificado o no accesible

- Guy, *Unsolved Problems in Number Theory*, 3.ª ed. (2004), problemas A2 y F11. [N]
- Stewart, tesis doctoral (Cambridge, 1976). [N] Solo la conozco por la cita de Stewart 2004.
- Luca–Shparlinski 2005 (BLMS, de pago). [S]
- Cobeli–Vâjâitu–Zaharescu 2000. [N]
- Banks–Luca–Shparlinski–Stichtenoth 2005, Trudgian 2014, Chen–Dai 2006, García 2007, Lev 2006, Broughan–Barnett 2009, Rokowska–Schinzel 1960, Murty–Wong 2002 y Mordell 1961. [S]
- Yi Yu, Zenodo 25015700 (acceso restringido). [N]
- La completitud de las listas, más allá de la coincidencia entre cálculos independientes. [N]
- El recuento 78.773 hasta 10^13 (edición pendiente de OEIS). [N]
- La revista en la que se publicó Beeren–Harvey–Trudgian. [N]
- Búsquedas de primos de Wilson posteriores a 2014. [N] No encontré ninguna.

## Apéndice D. Los 719 términos de A256519 menores que 10^8

Generados a partir de `notes/raw/b256519.txt` (b-file publicado). Coinciden con los 719 primeros términos del borrador y de la lista de Jain.

```text
   1–8            25       121       169       437       551       667       721      1037
   9–16         1159      1273      1349      1403      1541      1769      1943      2209
  17–24         2329      2363      2419      3071      3713      4087      5041      5111
  25–32         7313      8357      8479      9017     11357     11983     12673     16117
  33–40        16343     19043     19099     19879     21797     26657     27343     28261
  41–48        29279     33611     36917     38989     40321     40687     44689     50429
  49–56        51923     52043     54871     61337     71087     75499     77113     77411
  57–64        77653     81469     88531     94001    106507    107519    107587    118523
  65–72       123089    131207    132823    134149    139147    142069    142349    144143
  73–80       158177    174511    184027    194107    200099    215581    217927    230803
  81–88       240979    274657    277877    292511    311599    316969    319859    323731
  89–96       328747    357937    362881    365681    372703    375769    381397    385051
  97–104      391843    419521    423569    484513    538217    546577    557317    570007
 105–112      575381    583943    594361    598607    598837    625321    637807    641369
 113–120      655957    664457    670063    678043    682853    684899    694921    743569
 121–128      764707    773053    784607    801599    808141    844751    845609    849091
 129–136      888673    958649    997501   1003991   1004281   1004413   1058401   1060999
 137–144     1072579   1078793   1089871   1095937   1135829   1139647   1161623   1242613
 145–152     1255193   1305757   1349603   1365409   1374097   1410547   1424207   1444603
 153–160     1536751   1542731   1546079   1623509   1630301   1630567   1656817   1657577
 161–168     1703671   1738679   1786019   1793111   1837093   1895059   1927339   2008109
 169–176     2012441   2042473   2045201   2065237   2100457   2146849   2200337   2234371
 177–184     2236841   2251937   2264579   2269469   2273641   2290919   2322191   2400539
 185–192     2430067   2443943   2473507   2502061   2530481   2531839   2538581   2559391
 193–200     2633117   2654279   2726029   2740729   2754589   2768219   2772493   2776393
 201–208     2834003   2888261   2906797   2929897   2945843   2962919   2963641   2973781
 209–216     2973847   3058621   3159899   3195719   3232969   3299839   3403949   3416263
 217–224     3478733   3478837   3486433   3509131   3619601   3628801   3636497   3716939
 225–232     3732229   3759383   3879481   3914149   4071677   4076147   4193093   4193821
 233–240     4230599   4479341   4554293   4602683   4629061   4632311   4635227   4653791
 241–248     4684331   4711697   4727651   4731803   4770853   4784099   5022553   5061059
 249–256     5351449   5360429   5634401   5823173   5846213   5923861   6196303   6197003
 257–264     6307699   6342247   6387331   6482563   6537253   6594149   6760981   7033889
 265–272     7079881   7351793   7547653   7669391   8145341   8256319   8258681   8265967
 273–280     8313211   8502551   8532373   8800723   8899739   8923393   8930743   9054817
 281–288     9140657   9274297   9473489   9485029   9547397   9553163   9576509   9589439
 289–296     9624449   9737129  10580377  10620187  10654613  10656091  10688389  11481823
 297–304    11604017  11611373  11754011  11815057  12060773  12143357  12163153  12226891
 305–312    12268163  12296189  12444433  12602059  12711641  12743987  12817771  12835159
 313–320    12851557  12898481  12997661  13144997  13150013  13437553  13586171  13611317
 321–328    14255827  14256667  14429851  14451727  14588239  14710931  14712961  14725409
 329–336    15048533  15073139  15126637  15138289  15168173  15240371  15304781  15376553
 337–344    15492601  15600061  15800453  15916577  15995821  16351903  16514503  16537321
 345–352    16800013  17157851  17206613  17287037  17319517  17331409  17428001  17436187
 353–360    17561659  17712613  18011687  18017177  18062419  18139393  18346891  18544811
 361–368    18891563  18895447  18918037  19178041  19211771  19344617  19390781  19611299
 369–376    19693733  19747591  20003593  20164897  20324779  20412827  20641273  20972717
 377–384    21047251  21269929  21646169  21786697  21797977  22190999  22365143  22365617
 385–392    22439759  22440911  22453373  22458421  22653629  22671947  22764421  23229907
 393–400    23574533  23704097  23727553  23812171  23939011  23946311  24440957  24518909
 401–408    24884267  25059449  25063699  25140293  25156799  25170017  25381729  26154307
 409–416    26312191  26546581  26591167  26691211  26869789  26893483  27559369  27766927
 417–424    27865853  27966503  27996611  28005143  28055323  28291049  28523489  29017319
 425–432    29026229  29315129  29374277  29430343  29790889  29849023  29998807  30083461
 433–440    30087643  30195691  30521837  30740881  30900047  30974689  31174879  31335797
 441–448    31446347  31447007  31459049  31497047  31680157  31868329  32216047  32845453
 449–456    32987333  33000713  33298879  33432827  33509171  33737533  33856063  33884141
 457–464    34107263  34366051  34490413  34584097  34691873  34712123  34773293  34840961
 465–472    34916639  35035699  35095507  35299379  35370893  35380313  35734639  35762827
 473–480    35951941  36136939  36765317  36795827  36846277  36867791  36880061  37077583
 481–488    37302283  37384093  37600319  37654027  38003893  38021653  38316251  38703799
 489–496    38713901  39380059  39409679  39678377  39777329  40004711  40451759  40549669
 497–504    41051743  41481079  41606573  41946943  41950477  42001331  42061813  42077093
 505–512    42093847  42110087  42265807  42295829  42381791  42422063  42717743  42841973
 513–520    42887101  42946949  42956197  43026943  43036003  43458949  44162429  44451509
 521–528    44891897  45210619  45613157  45641543  45759209  46779209  46816529  46941511
 529–536    47107363  48527131  48874117  49039153  49555201  49612729  49870663  49886399
 537–544    50164381  50243849  50283371  50342959  50389643  50613487  51159019  51178691
 545–552    51217307  51364823  51446587  51550727  51794551  51896203  52590983  52822841
 553–560    52829629  53037967  53307613  53329363  53372717  53442451  53528017  53547269
 561–568    53709811  54055877  54127483  54333821  54586187  55410833  55681651  56533247
 569–576    57107639  57539761  57935687  58074979  58177661  58386157  58903583  58910717
 577–584    59577937  59602519  60011599  60336971  60598507  60707567  60922691  60990967
 585–592    61282751  61588057  61659569  61713317  61774613  61873397  61885199  62528761
 593–600    63596431  64010179  64052029  64052641  64361789  64630171  64993367  65346581
 601–608    65535409  66024019  66258967  66366121  66427807  66667247  66751913  67213709
 609–616    67536239  67781837  67825621  67863311  68111249  68339879  68484253  68591101
 617–624    68787317  69157519  69213929  69517061  69517223  69581293  69731749  70017257
 625–632    70176551  70201273  70224821  70738763  71840597  71883523  72164537  72219101
 633–640    72252563  72479951  72895607  73272769  73899061  74162321  74518099  75113351
 641–648    75231301  75280211  75441283  76393171  76635841  77875253  78270307  78273823
 649–656    78339229  78704077  78986731  80014889  80148109  80396401  80712031  81348409
 657–664    81807359  81970877  82327771  82490021  83233687  84086377  84114559  84307039
 665–672    84350423  84378121  84402869  84749317  84895997  85498463  85806697  85841251
 673–680    85849103  85855723  85870663  86193131  86352139  86470999  86507387  86604373
 681–688    86793821  87123899  87667003  88017841  88717253  89832601  90058273  90611867
 689–696    90648821  90672289  90850061  90916333  90962771  91081849  91380463  91753517
 697–704    91990721  92237051  92418727  92611021  93147547  93351859  93552913  93690239
 705–712    93783163  94048649  94297789  94828417  94877413  94888403  95294483  95809027
 713–719    96065449  96412307  96809173  96956053  98449049  99614869  99795337
```

Primer término: 25. Último término menor que 10^8: a(719) = 99.795.337. Siguiente término: a(720) = 100227431.
