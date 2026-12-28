# Contratos y límites

Las matrices se almacenan por filas y las capacidades se expresan en elementos.
El llamador mantiene vivos los buffers durante cada llamada. No se retienen
punteros de usuario. No se admite aliasing entre workspace, entrada y salida.

HomeoFSTC usa interpolación lineal entre muestras para integrar tiempo en banda.
En bandas relativas se interpolan los límites calculados en los extremos.
Se exige separar discontinuidades. El tiempo de recuperación se mide desde
shock_end hasta el inicio del primer intervalo dentro de banda que satisface
dwell. Si el horizonte no permite observarlo se devuelve NAN y
recovery_observed=0. La IAE requiere referencia. El Jacobiano usa pasos
absolutos por coordenada suministrados por el llamador. Un campo fallido puede
dejar la matriz parcial. La clasificación espectral es una linealización
congelada de dimensión 1 o 2. El llamador verifica equilibrio y restricciones.
Los ciclos del proveedor se clasifican por signo local. Los conteos no miden
dominancia. La historia de retardos requiere tratamiento adicional.

EntroFSTC recibe cantidades no negativas y comparables. Usa logaritmo natural.
La distribución de suma cero se rechaza. Para un elemento H normalizada es cero
por convención. KL devuelve EF_INFINITE si el soporte nominal excluye masa
positiva. La jerarquía supone grupos disjuntos. Los promedios temporales usan
trapecios sobre los valores de los indicadores. ef_integrate_rate integra tasas
no negativas. ef_production calcula el producto escalar de flujos y fuerzas
conjugados, con unidades verificadas por el consumidor. No transforma pérdidas
de material o dinero en entropía física.

Los adaptadores ModelFSTC consumen punteros prestados y dependen de la versión
0.3.0. La sesión usa el estado dinámico completo, incluidas etapas de retardo.
La clasificación de estabilidad con retardos no queda resuelta por el espectro
instantáneo. La evaluación local del campo del proveedor no utiliza tiempo
explícito. Validar límites y unidades en cada aplicación.
