module Main where

-- Reusable report rows share two derived fields. Some rows never need
-- the text width or the adjusted reading.
data Row = Row Int Int Int

row :: Int -> Row
row n = let reading = n*19 `rem` 107
            adjusted = reading*3 + n
            width = length (show adjusted)
        in Row reading adjusted width

total :: Int -> [Row] -> Int
total a [] = a
total a (Row x y w:xs) = let next = if x < 50 then a+x else a+y-w
                         in next `seq` total next xs

main = do
  c <- getChar
  let xs = map row [1..fromEnum c*440]
  print (total 0 xs,total 1 (take 60 xs))
