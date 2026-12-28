module Main where

-- Classify rows by whether a value crosses either of two moving limits.
-- The two predicates see the same row, but can stop at different points.
count :: Int -> [[Int]] -> Int -> Int
count 0 _ acc = acc
count i (row:rows) acc =
  let upper = 850 + i `rem` 160
      lower = i `rem` 81
      score = if any (>upper) row then 1 else if all (>=lower) row then 2 else 0
      next = acc + score
  in next `seq` count (i-1) rows next

main = do
  c <- getChar
  let n = fromEnum c
      row r = [(i*113+r*73+n) `mod` 997 | i <- [1..48::Int]]
  print (count (n*220) (cycle (map row [1..90])) 0)
