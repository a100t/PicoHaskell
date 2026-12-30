module StaticRoots where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

-- Retain top-level data and a cached failure through several collections.
table :: [Int]
table = reverse [1..4096]

failed :: Int
failed = throw (Fault (head table))

scale :: Int -> Int
scale x = if x < 5 then x else x+x

-- The scalar application can have a shared boxed result. A closed local
-- list computation instead needs a fresh update cell for each invocation.
sample :: Int -> (Int,Int,Int)
sample n = let big = scale 2000000000000000000
               xs = reverse [1..1500]
           in (big+n, xs !! n, big-n)

observe :: IO ()
observe = catch (evaluate failed >>= print) (\(Fault v) -> print v)

main = do
  observe
  print (sample 1,head table)
  print (length (reverse [1..9000::Int]))
  print (sample 12,last table)
  observe
