# title : seikei.awk - 簡易インチキフォーマッタ
# begin : 2026-10-08 00:35:21 
# usage : awk -f seikei.awk numbers_list.txt > numbers.tbl

{ 
  num  = $1
  date = $2
  num3 = $3
  num4 = $4
  idx2 = index(date, "月")
  idx3 = index(date, "日")

  yr = substr(date, 1, 4)
  if (idx2 == 9) {
    mt = substr(date, 8, 1)
    if (idx3 == 13) {
      dt = substr(date, 12, 1)
    } else {
      dt = substr(date, 12, 2)
    }
  } else
  if (idx2 == 10) {
    mt = substr(date, 8, 2)
    if (idx3 == 14) {
      dt = substr(date, 13, 1)
    } else {
      dt = substr(date, 13, 2)
    }
  }
  
  printf "第%04d回\t%04d-%02d-%02d\t%s\t%s\n", NR, yr, mt, dt, num3, num4
#  printf "%s\t%d (%d, %d)\n", date, length(date), idx2, idx3
}

