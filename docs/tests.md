# Casos de prueba

Datos de referencia: `data/hoja_1.cdf`.

| Expresión | Valor esperado | Prueba |
|---|---:|---|
| `=A1` | `12.000000` | Referencia simple a celda existente. |
| `=42` | `42.000000` | Literal numérico. |
| `=A1+A2*2` | `32.000000` | Precedencia de multiplicación sobre suma. |
| `=(A1+A2)*2` | `44.000000` | Uso de paréntesis para alterar precedencia. |
| `=-A4` | `2.000000` | Operador unario negativo. |
| `=A1/A2` | `1.200000` | División correcta. |
| `=A1/0` | Error semántico: división entre cero | Detección de división por cero. |
| `=A1/B3` | Error semántico: división entre cero | Detección de división por cero. |
| `=A1>A2` | `1.000000` | Comparación mayor que verdadera. |
| `=A1<A2` | `0.000000` | Comparación menor que falsa. |
| `=A1=A2` | `0.000000` | Comparación de igualdad. |
| `=A1<>A2` | `1.000000` | Comparación de desigualdad. |
| `=SUM(A1:A3)` | `27.000000` | Suma de rango vertical. |
| `=SUM(A1:A3,1)` | `28.000000` | Función variádica mezclando rango y literal. |
| `=AVERAGE(A1:A3)` | `9.000000` | Media de rango usando tamaño real del rango. |
| `=MIN(A1:A4,B1)` | `-2.000000` | Mínimo con rango y celda suelta. |
| `=MAX(A1:A4,B1)` | `12.000000` | Máximo con rango y celda suelta. |
| `=COUNT(A1:A3,B1)` | `4.000000` | Conteo de elementos expandiendo rangos. |
| `=PRODUCT(A1:A3)` | `600.000000` | Producto de todos los valores de un rango. |
| `=ABS(A4)` | `2.000000` | Función unaria `ABS`. |
| `=FLOOR(3.9)` | `3.000000` | Función unaria `FLOOR`. |
| `=CEIL(3.1)` | `4.000000` | Función unaria `CEIL`. |
| `=ROUND(3.6)` | `4.000000` | Función unaria `ROUND`. |
| `=IF(A1>A2,100,200)` | `100.000000` | `IF` con condición verdadera. |
| `=IF(A1<A2,100,200)` | `200.000000` | `IF` con condición falsa. |
| `=SUM(A1:B1)` | `16.000000` | Rango horizontal válido. |
| `=Z99+ZZZZ1` | `3000.000000` | Referencias con columnas largas. |
| `=C1` | Error semántico: celda sin valor asignado | Referencia a celda inexistente. |
| `=SUM(A1:B2)` | Error semántico: no se admiten rangos matriciales | Rechazar rangos rectangulares. |
| `=SUM(A3:A1)` | Error semántico: inconsistencia en el acceso | Rechazar rangos invertidos. |
| `=SUM(A1:A5)` | Error semántico: celda sin valor asignado | Rango con alguna celda inexistente. |
| `=ABS(A1:A3)` | Error semántico: función no acepta rangos | Rechazar uso de rango en una función unaria. |
| `=ABS(A1,A2)` | Error semántico: esperaba un único argumento | Validación de aridad en funciones unarias. |
| `=IF(A1,100,200)` | Error semántico: esperaba una comparación | Validación de condición de `IF`. |
| `=IF(A1>A2,100)` | Error semántico: `IF` esperaba 3 argumentos | Validación de aridad de `IF`. |
| `=UNKNOWN(A1)` | Error semántico: función no definida | Rechaza funciones no definidas. |
| `SUM(A1:A3)` | Error de sintaxis: se esperaba `=` o `?` | Consulta sin símbolo inicial. |
| `=SUM(A1,)` | Error de sintaxis: coma mal situada | Coma antes de cerrar argumentos. |
| `=SUM(A1 A2)` | Error de sintaxis: falta operador | Dos expresiones contiguas sin operador. |
| `=SUM(A1:A3` | Error de sintaxis: se esperaba `)` | Paréntesis desbalanceado. |
| `=SUM(A1:)` | Error de sintaxis: formato de rango incorrecto | Rango incompleto. |
| `?SUM` | Muestra ayuda de `SUM` | Consulta de ayuda válida. |
| `?` | Error de sintaxis: se esperaba función | Consulta de ayuda incompleta. |
