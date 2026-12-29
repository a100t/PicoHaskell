module NumberedRows where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

main = do
  let bad = throw (Fault 19) :: Int
      broken = throw (Fault 23) :: [Int]
      rows = zip [0..] (bad : reverse [1..4000]) :: [(Int,Int)]
      loop = 8 : loop :: [Int]
  print (fst (last rows),take 3 (drop 1 rows),fst (head rows))
  observe (snd (head rows))
  print (take 5 (zip loop [3..] :: [(Int,Int)]))
  print (zip [9223372036854775806..] loop :: [(Int,Int)])
  print (zip loop [9223372036854775806..] :: [(Int,Int)])
  -- zip inspects the left list first, even at the end of the range.
  observe (length (zip [9223372036854775807..] (bad:broken) :: [(Int,Int)]))
  observe (length (zip (bad:broken) [9223372036854775807..] :: [(Int,Int)]))
  print (zip ['\x10ffff'..] [1,2::Int])
  print (zip [9223372036854775807..] [1,2::Int] :: [(Integer,Int)])
  let zip _ ys = take 2 ys
  print (zip [0..] [11,12,13::Int])
