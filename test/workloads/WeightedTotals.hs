module Main where

-- Reuse a sequence of signed measurements for a weighted total, a sum
-- of outliers, and an order-independent product of the selected factors.
samples :: Int -> Int -> [Int]
samples 0 _ = []
samples n seed = let k = (73*seed + n) `rem` 4093
                 in (k-2046) : samples (n-1) k

totals :: Int -> [Int] -> (Int,Int,Int)
totals offset xs =
  (foldr (+) offset (map (\n -> (11*n+offset) `quot` 7) xs),
   sum (filter (\n -> n > offset || n < (-1000)) xs),
   product (filter (\n -> n `rem` 2 /= 0) xs))

main = do
  c <- getChar
  let n = fromEnum c
  print (totals n (samples (n*700) n))
