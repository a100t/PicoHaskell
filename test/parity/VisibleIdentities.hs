module VisibleIdentities where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

-- The mapper and suffix can be values, completed updates or suspended
-- exceptions. A demand on the spine is not a demand on either argument.
build :: (Int -> Int) -> [Int] -> [Int] -> [Int]
build f xs ys = map f (xs ++ ys)

main = do
  let bad = throw (Fault 31) :: Int
      broken = throw (Fault 32) :: [Int]
      missing = throw (Fault 33) :: Int -> Int
      xs = reverse [1..5000::Int]
      ring = 1 : bad : ring
      suffix = drop 5000 xs
      same = head [id,missing]
  print (null suffix,same 17)
  print (take 4 (build same xs suffix),last (build same xs suffix))
  print (take 3 (build (const 7) ring broken))
  observe (length (take 40 (build missing ring broken)))
  observe (head (build missing [1] broken))
  observe (length (build (const bad) xs []))
  observe (head (build (const bad) [1] broken))
  observe (head (build id (7:broken) []))
  observe (last (build id [bad,4] broken))
  let id n = n+3
      const n x = n-x
  print (build id [1,2] [],build (const 11) [3,4] [5])
