module Main where

-- Aggregate a stream of status messages. The starting character and
-- message lengths determine the checksum of each run.
status :: Int -> String
status n | n < 17 = "missing field"
         | n < 23 = "invalid offset"
         | n < 41 = "busy (retry)"
         | n < 46 = "unknown \x3bb"
         | otherwise = "accepted"

report :: Int -> Int -> Int
report 0 acc = acc
report n acc = let label = status ((n*7+acc) `rem` 79)
                   next = (acc*11 + length label + fromEnum (head label)) `rem` 1000003
               in next `seq` report (n-1) next

main = do
  c <- getChar
  print (report (fromEnum c*900) (fromEnum c))
