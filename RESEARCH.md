# Diario de investigación — Problema de Erdős #1073

Objetivo: estudiar A(x) = #{u < x compuesto : u | n!+1 para algún n} y la pregunta
de si A(x) ≤ x^{o(1)} (https://www.erdosproblems.com/1073), para enviarlo a
erdosproblemaday.com.

## 2026-12-21

- Repositorio creado. Identidad de git: nombre público y correo `noreply` de GitHub
  (no se usa ningún correo personal).
- Revisión bibliográfica y de estado delegada a un agente de investigación
  (resultado en `notes/literature.md`).
- `code/sweep.c` + `code/combine.py`: cálculo exacto. Reproduce los nueve valores
  certificados por la web: A(10²)=1, A(10³)=7, A(10⁴)=28, A(10⁵)=60, A(10⁶)=131,
  A(10⁷)=290, A(10⁸)=719, A(1,5·10⁸)=850, A(2·10⁸)=960.
- Nuevos valores (aún sin verificación independiente): A(10⁹)=1837,
  A(10¹⁰)=4562, A(10¹¹)=11602 (21 s con 14 hilos).
