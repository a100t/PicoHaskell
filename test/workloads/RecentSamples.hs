module Main where

-- Report only the most recent samples of a long stream. The requested
-- history length and the timestamps depend on the input.
recent :: Int -> [Int] -> [Int]
recent n xs = take n (reverse xs)

main = do
  c <- getChar
  let n = fromEnum c
      samples = map (\i -> (i*37+n) `mod` 4093) [1..n*1200]
      offsets = [n,n+3..n*3000]
  print (recent (n `mod` 50) samples,take 8 (reverse offsets))
