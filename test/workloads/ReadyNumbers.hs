module Main where

-- Read one stream twice: first compute its total, then use each reading
-- as the centre of a tolerance interval and count the outliers.
interval :: Int -> Int -> (Int,Int)
interval radius centre = (centre-radius,centre+radius)

count :: Int -> Int -> [(Int,Int)] -> Int
count _ acc [] = acc
count mean acc ((lo,hi):xs) =
  let next = if mean < lo || mean > hi then acc+1 else acc
  in next `seq` count mean next xs

main = do
  c <- getChar
  let radius = fromEnum c
      n = radius*650
      readings = map (\i -> (i*73+radius) `rem` 997) [1..n]
      mean = sum readings `quot` n
  print (mean,count mean 0 (map (interval radius) readings))
