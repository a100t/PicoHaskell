module Main where

-- An event reducer can stop a stream, skip a record or return one whose
-- payload is evaluated separately. Two consumers share the result.
select :: Int -> Int -> [Int] -> [Int]
select limit i more
  | i > limit = []
  | i `rem` 5 == 2 = more
  | otherwise = (i*11 `rem` 97) : more

main = do
  c <- getChar
  let n = fromEnum c
      events = foldr (select (n*700)) [] [1..]
  print (take 3 events, sum events, length events)
