module ComparisonPaths where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

-- Exercise branches as well as first-class comparison functions. In
-- particular, neither greater-than test is the negation of a test on NaN.
flags x y = [if x == y then 'e' else '-', if x /= y then 'n' else '-',
             if x <  y then 'l' else '-', if x <= y then 'L' else '-',
             if x >  y then 'g' else '-', if x >= y then 'G' else '-']

around :: Int -> (Bool,Bool,Int,Int)
around x = let lo = min x 7
               hi = max (-3) x
           in lo `seq` hi `seq` (if x < (-1) then True else False,
                                 if 0 <= x then True else False,lo,hi)

-- Comparing the two lists can move both roots. The chosen list is used
-- afterwards, and no comparison should demand past the first difference.
choose :: [Int] -> [Int] -> (Int,Int)
choose xs ys = let lo = min xs ys
                   hi = max xs ys
               in lo `seq` hi `seq` (lo !! 3000,hi !! 3000)

main = do
  let ns = [minBound,-2305843009213693953,-2305843009213693952,-1,0,1,
            2305843009213693951,2305843009213693952,maxBound] :: [Int]
  print (map around ns)
  print [flags x y | x <- ns, y <- ns]
  let nan = 0.0 / 0.0 :: Double
  print (flags nan 1, flags 1 nan, flags nan nan, flags (-0.0) (0.0::Double))
  print [f nan 1 | f <- [(==),(/=),(<),(<=),(>),(>=)]]
  print (flags '\x10ffff' '\0', flags [1,2::Int] [1,2,3])
  let bad = throw (Fault 41) :: Int
      xs = [1..3000] ++ [9,bad]
      ys = reverse [3000,2999..1] ++ [4,bad]
  print (choose xs ys)
  catch (print (if [1,bad] >= [1,2] then 1 else 0)) (\(Fault n) -> print n)
