module UpdatedOperands where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

-- Delay several applications of the same two inputs. Evaluation of a
-- sibling can update either operand before the result is inspected.
results :: Int -> Int -> (Int,Int,Int,Int,Int)
results x y = (x+y,x-y,x*y,x `quot` y,x `rem` y)

check :: Int -> Int -> IO ()
check x y = do
  let (a,b,c,d,e) = results x y
  observe b
  observe a
  observe c
  observe d
  observe e

main = do
  let xs = map (\i -> 7*i-13) [1..3000] :: [Int]
      bad = throw (Fault 71) :: Int
      zero = length (take 0 xs)
  print (sum xs)
  check (head xs) (last xs)
  check (maxBound - head xs) (xs !! 7)
  check (minBound + last xs) (-3)
  check bad 7
  check 9 bad
  let (a,_,_,_,_) = results 42 zero
  observe a
  print (take 2 (map (const 8) [bad+1,1 `div` zero]))
