module FoldUnwind where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

data Acc = Acc !Int

value :: Acc -> Int
value (Acc n) = n

combine :: Int -> Acc -> Acc
combine x (Acc n) = Acc (x-n)

-- The inner reduction can throw while an outer reduction still holds
-- a vector of pending elements. Both vectors must be released on exit.
step :: Int -> Int -> Acc -> Acc
step key x (Acc n) =
  let start = if x == key then throw (Fault key) else Acc n
  in if x == 3 then foldr combine start [1..257] else Acc (x+n)

recover :: Fault -> IO Int
recover (Fault n) = return n

attempt :: Int -> IO Int
attempt i = do
  let xs = if i `rem` 2 == 0 then [1..1024] ++ throw (Fault i) else [1..1024]
      key = if i `rem` 3 == 0 then 3 else 0
      z = if key == 0 then throw (Fault i) else Acc 0
  catch (evaluate (value (foldr (step key) z xs))) recover

main = do
  results <- mapM attempt [1..60]
  print (sum results)
  print (value (foldr (step 0) (Acc 5) [1..1000]))
  print (value (foldr combine (Acc 7) [1..5000]))
