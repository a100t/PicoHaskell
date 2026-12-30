module Main where

-- A batch can be passed through unchanged, adjusted, or replaced with
-- a default reading. Some batches also have a calibration trailer.
summarize :: (Int -> Int) -> [Int] -> [Int] -> Int
summarize adjust batch trailer = go 0 (map adjust (batch ++ trailer))
  where
    go a [] = a
    go a (v:vs) = let b = (a*11 + v) `rem` 1000003 in b `seq` go b vs

batches :: Int -> [Int] -> Int -> Int
batches 0 _ a = a
batches n xs a =
  let part = case n `rem` 5 of
        0 -> summarize (+n) xs [n]
        1 -> summarize (const n) xs []
        2 -> summarize id xs [n,0]
        _ -> summarize id xs []
      b = a+part
  in b `seq` batches (n-1) xs b

main = do
  c <- getChar
  let n = fromEnum c
  print (batches (n*9) (reverse [1..n+40]) 0)
