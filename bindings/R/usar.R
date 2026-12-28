# Pasar la ruta al módulo nativo de la biblioteca compartida principal.
homeo_nativo <- function(library_path, t, x, low, high, reg, shock, dwell=0) {
  stopifnot(length(t)==length(x),length(t)>=2)
  dll <- dyn.load(library_path)
  on.exit(dyn.unload(dll[["path"]]))
  a <- .C("hf_r_audit",as.double(t),as.double(x),as.integer(length(t)),
          as.double(low),as.double(high),as.double(reg),as.double(shock),
          as.double(dwell),result=double(5),status=integer(1),PACKAGE=dll[["name"]])
  if(a$status!=0) stop("Estado nativo ",a$status)
  setNames(a$result,c("viable_total","viable_regimen","excursion","recuperacion","observada"))
}
