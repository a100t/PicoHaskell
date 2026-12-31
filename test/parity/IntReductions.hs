module IntReductions where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

mapped :: (Int -> Int) -> Int -> [Int] -> Int
mapped f z xs = foldr (+) z (map f xs)

selected :: (Int -> Bool) -> Int -> [Int] -> Int
selected p z xs = foldr (*) z (filter p xs)

main = do
  let bad = throw (Fault 41) :: Int
      broken = throw (Fault 42) :: [Int]
      xs = [minBound,3,maxBound,0,-5,2305843009213693952] :: [Int]
      grow i = length (reverse [1..i]) + i
  print (mapped (\i -> 3*i+1) 19 xs,selected (/=0) 7 xs)
  print (sum (filter (<0) xs),product (map (\i -> i*2+1) xs))
  observe (mapped undefined 17 [])
  observe (selected undefined 23 [])
  observe (mapped (const 8) 5 [bad,bad])
  observe (selected (const False) 9 [bad,bad])
  observe (selected (const True) 0 [bad])
  observe (mapped (+1) 7 (1:broken))
  observe (selected (const False) bad [1,2,3])
  observe (product (map (\x -> if x == 3 then bad else 0) [1..4::Int]))
  observe (mapped grow 4 [1..200])
  observe (selected (\x -> grow x < 27) 1 [1..200])
  let shared = map (\x -> x*9) xs
  print (sum shared,reverse shared)
  print (foldr (-) 5 (map (+1) xs))
  print (foldr const bad (map (+2) (1:broken)))
  print (sum (map (\x -> toInteger x * 10^27) xs) :: Integer)
  print (foldr (+) 0.5 (map (\x -> if x < 0 then 1.25 else 0.25) xs) :: Double)
