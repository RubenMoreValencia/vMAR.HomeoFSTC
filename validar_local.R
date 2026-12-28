# Ejecutar con la raíz del repositorio como directorio de trabajo.
raiz <- normalizePath(getwd())
run <- function(cmd,args) {
  rc <- system2(cmd,args)
  if(rc!=0) stop("Falló ",cmd," (",rc,")")
}
run("cmake",c("-S",shQuote(raiz),"-B","build-release","-DCMAKE_BUILD_TYPE=Release","-DVF_WITH_R=ON"))
run("cmake",c("--build","build-release","--parallel","4"))
run("ctest",c("--test-dir","build-release","--output-on-failure"))
run("cmake",c("--install","build-release","--prefix",shQuote(file.path(raiz,"stage"))))
run("cmake",c("-S",shQuote(raiz),"-B","build-san","-DCMAKE_BUILD_TYPE=Debug","-DVF_SANITIZE=ON"))
run("cmake",c("--build","build-san","--parallel","4"))
run("ctest",c("--test-dir","build-san","--output-on-failure"))
cat("Validación local completada. Revisar evidencia antes de publicar.\n")
