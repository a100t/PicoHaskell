module Main where

-- A shared timetable. Checkpoint intervals cross midnight in both
-- directions. Keep the early timestamps for a second, shorter report.
summary :: Int -> [Int] -> Int
summary acc [] = acc
summary acc (t:ts) = let v = (acc*31 + t `mod` 1440) `rem` 1000003
                     in v `seq` summary v ts

main = do
  c <- getChar
  let n = fromEnum c
      ticks = [-n,-n+7..n*6300]
      recent = [n*3600,n*3600-11..0]
  print (summary n ticks,summary 0 recent,summary 1 (take (n*30) ticks))
