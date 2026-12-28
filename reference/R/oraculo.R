# Oráculo independiente para bandas absolutas, sin invocar C.
homeo_oraculo <- function(t, x, low, high, reg = t[1]) {
  stopifnot(length(t) == length(x), length(t) >= 2, all(diff(t)>0), low<=high)
  total <- regimen <- 0
  for (i in seq_len(length(t)-1)) {
    a <- x[i]; b <- x[i+1]; lo <- 0; hi <- 1
    for (v in list(c(a-low,b-low),c(high-a,high-b))) {
      if (all(v<0)) { hi <- -1; break }
      if (v[1]<0) lo <- max(lo,v[1]/(v[1]-v[2]))
      if (v[2]<0) hi <- min(hi,v[1]/(v[1]-v[2]))
    }
    if (hi>=lo) {
      dt <- t[i+1]-t[i]
      total <- total+dt*(hi-lo)
      regimen <- regimen+max(0,t[i]+dt*hi-max(t[i]+dt*lo,reg))
    }
  }
  c(total=100*total/diff(range(t)), regimen=100*regimen/(max(t)-max(min(t),reg)))
}
