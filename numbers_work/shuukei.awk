# title : shuukei.awk - 
# begin : 2026-10-07 21:43:31 
# note  : Numbers mini の出現数字を集計する. ついでに Χ²も計算するヨ
# usage : awk -f shuukei.awk numbers_list.txt | sort 

$0 != "" {
  num[ substr($3, 2, 2) ] += 1
}
END {
  printf "*** recorded %d\n", NR
  sum = 0
  for ( idx in num ) {
    printf "%02d : %d\t%g\n", idx, num[idx], NR*0.01
    sum += (num[idx]-NR*0.01)*(num[idx]-NR*0.01)/(NR*0.01)
  }
  printf "*** chi^2 = %g\n", sum
}

