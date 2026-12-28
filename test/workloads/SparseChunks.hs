module Main where

-- Expand occasional samples into short reports; most entries produce
-- nothing. Two consumers retain and reuse the emitted sequence.
report :: Int -> Int -> [Int]
report period i | i `mod` period == 0 = [i,i+1,i+2]
                | i `mod` 71 == 0 = [-i]
                | otherwise = []

main = do
  c <- getChar
  let n = fromEnum c
      values = concat (map (report (11 + n `mod` 19)) [1..n*1000])
  print (sum values,take 3 values,last values)
