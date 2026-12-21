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
- **Con g(p) ≤ 3p^{2/3}** (Lema 8, prueba propia con constante explícita), la constante baja
  de 0,8561 a **c = Σ_s I_s(3/(3s+2)) = 0,5925…**. La versión sin el Hecho 7 da 2,4333….
- **Observación general:** g(p) ≤ p^{o(1)} implicaría A(x) = o(x/log x).
- Pendiente: segunda revisión adversarial de la nueva §2.

### Heurística y distribución de g(p)
- `code/model.c` es una implementación propia del modelo de Jain. Datos frente a modelo:
  10⁸ → 719/753, 10⁹ → 1837/1819.
- **Nuevo** (no está en Jain): ley límite para g(p),
  g(p) = 1 + B + 2·Pois(1/4) + Pois(1/2), con B ~ Bernoulli(1/2) si p ≡ 3 (mod 4) y B = 0
  si p ≡ 1 (mod 4). Sale de la estructura de pares del Lema 3.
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
