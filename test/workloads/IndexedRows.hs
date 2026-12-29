module Main where

-- Rows are numbered twice, before and after removing masked readings.
-- Keep the original number for a position-dependent checksum.
readings :: Int -> Int -> [Int]
readings 0 _ = []
readings n x = let y = (x*19+n) `rem` 997 in y : readings (n-1) y

digest :: Int -> [((Int,Int),Int)] -> Int
digest acc [] = acc
digest acc (((i,x),j):xs) = let next = (acc*31+(i-j)*x) `rem` 1000003
                           in next `seq` digest next xs

main = do
  c <- getChar
  let n = fromEnum c
      rows = zip [1..] (readings (n*600) n)
      kept = filter (\(_,x) -> x > n) rows
  print (digest 0 (zip kept [0..]),take 2 rows)
