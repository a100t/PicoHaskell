module BindingGroups where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

-- Mutually recursive closures have different capture lists. Their cycles
-- must survive a collection, including an update to a failed binding.
bundle :: Int -> Int -> ([Int],[Int],Int,Int)
bundle n k =
  let a = n:b
      b = k:a
      z = sum (take 6000 a)
      bad = if n > k then throw (Fault z) else z
  in (a,b,z,bad)

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

choose :: Int -> Int -> (Int -> Int,Int -> Int)
choose x y = let f n = if n <= 0 then x else g (n-1)
                 g n = if n <= 0 then y-x else f (n-1)
             in (g,f)

main = do
  let (a,b,z,bad) = bundle 17 5
      (g,f) = choose z 42
  print (take 4 a,take 4 b)
  observe bad
  print (last (take 5000 a), f 101,g 120)
  observe bad
  print (take 5 b,z)
