args <- commandArgs(trailingOnly=TRUE)
source(file.path(args[2],"reference/R/oraculo.R"),encoding="UTF-8")
source(file.path(args[2],"bindings/R/usar.R"),encoding="UTF-8")
t<-c(0,1,3,4);x<-c(-2,0,0,0)
a<-homeo_nativo(args[1],t,x,-1,1,0,0,1)
b<-homeo_oraculo(t,x,-1,1)
stopifnot(abs(a["viable_total"]-b["total"])<1e-10,
          abs(a["viable_regimen"]-b["regimen"])<1e-10,
          abs(a["recuperacion"]-.5)<1e-10)
cat("HomeoFSTC R oracle PASS\n")
