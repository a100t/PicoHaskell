module SelectedMaps where

import Control.Exception
import qualified Data.ByteString as B
import qualified Data.List as L
import qualified Data.Text as T

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

total :: (Int -> Bool) -> (Int -> Int) -> [Int] -> Int
total p f xs = sum (map f (filter p xs))

collect :: (Int -> Bool) -> (Int -> Int) -> [Int] -> [Int]
collect p f xs = L.foldl' (\ys y -> y:ys) [] (map f (filter p xs))

walk _ a [] = a
walk step a (x:xs) = let b = step a x in b `seq` walk step b xs

main = do
  let bad = throw (Fault 13) :: Int
      broken = throw (Fault 17) :: [Int]
      grow i = length (reverse [1..i])
      positive x = if x > 0 then x else bad
      xs = [-5..200::Int]
  observe (total undefined undefined [])
  observe (total (const False) undefined [bad,bad])
  observe (total (const True) (const 4) [bad,5])
  observe (total (>0) positive xs)
  observe (total (\x -> grow x > 5) grow xs)
  observe (total (<0) undefined (1:broken))
  observe (total (const True) positive [1,0])
  observe (product (map (\x -> if x == 3 then bad else 0) (filter (>0) xs)))
  observe (walk (\_ y -> y) bad (map (+1) (filter (>3) xs)))
  let stored = collect (const True) positive [1,0,3]
  observe (length stored)
  observe (head stored)
  observe (stored !! 1)
  let text = T.pack "A\0\x3bb\x1f680\t"
      bytes = B.drop 1 (B.pack [8,9,0,255,10])
  print (sum (map fromEnum (filter (/='\0') (T.unpack text))))
  print (L.foldl' (-) 20 (map fromEnum (filter (>9) (B.unpack bytes))))
  observe (sum (map (const bad) (filter (const False) (B.unpack bytes))))
  let kept = filter (>10) xs
  print (sum (map (*2) kept),take 3 kept)
