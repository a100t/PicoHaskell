module ReverseWindow where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

window :: Int -> [Int] -> [Int]
window k xs = take k (reverse xs)

observe :: Int -> IO ()
observe n = catch (evaluate n >>= print) (\(Fault i) -> print i)

main = do
  let bad = throw (Fault 37) :: Int
      broken = throw (Fault 41) :: [Int]
      xs = map (\x -> x*7) [1..5000] :: [Int]
  print (window 0 broken,window (-2) broken,window minBound broken)
  print (window 7 [],window 1 [1],window 4 [1,2],window maxBound [1,2,3])
  print (window 2 [bad,bad,3,4],length (window 2 [bad,bad]))
  observe (length (window bad broken))
  observe (length (window 1 (bad:broken)))
  observe (head (window 1 [1,bad]))
  observe (head (reverse (bad:broken)))
  observe (head (reverse [bad,3]))
  let recent = window 33 xs
  print (take 4 recent,last recent,take 4 xs,window 2 xs)
  let rev = reverse xs
  print (take 2 rev,last rev)
  let take _ _ = [11::Int]
  print (take 7 (reverse broken))
