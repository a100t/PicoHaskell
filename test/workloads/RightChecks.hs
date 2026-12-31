module Main where

-- A strict summary built from the end of each block. The accumulator
-- constructor is inspected before any particular element is needed.
data Summary = Summary !Int !Int

add :: Int -> Summary -> Summary
add n (Summary a b) = Summary (n-a) ((b*11+n) `rem` 1000003)

block :: Int -> Int -> Int
block k n = case foldr add (Summary k 1) [1..n] of
  Summary x y -> x+y

main = do
  c <- getChar
  let n = fromEnum c
  print (block n (n*1100),sum (map (\k -> block k 13) [1..n*32]))
