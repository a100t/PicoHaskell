module CallOperands where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

data Bundle = Bundle String Char Int (Int -> Int) [Int] Bool
data Strict = Strict !Int String !Int

-- The same moving list is passed before and after an allocating operand.
-- The closed function and global value can be read directly at the call.
shared :: [Int]
shared = reverse [1..3000]

combine :: (Int -> Int) -> [Int] -> Char -> Int -> [Int] -> Bool -> Bundle
combine f xs c n ys b = Bundle "tag" c (f n) f (if b then xs else ys) b

inspect :: Bundle -> (String,Char,Int,Int,Int,Bool)
inspect (Bundle label c x f xs b) = (label,c,x,f (head xs),last xs,b)

add :: Int -> Int -> Int
add x y = x+y

loop :: Int -> [Int] -> [Int] -> (Int -> Int) -> Int
loop 0 xs ys f = head xs - last ys + f 11
loop n xs ys _ = loop (n-1) ys xs (add 3)

main = do
  let bad = throw (Fault 17) :: Int
      xs = take 600 (drop 2 shared)
      part = combine (add 1) xs
  print (inspect (combine (\x -> x-1) shared '\x1f680' 9223372036854775807 xs True))
  print (inspect (part '\0' (-536870912) shared False))
  print (inspect (Bundle "other" 'Q' 536870912 (add 9) shared False))
  print (loop 6001 xs shared undefined)
  print (map (\x -> (x,True,'a',[],add x 1)) (take 4 xs) :: [(Int,Bool,Char,[Int],Int)])
  catch (evaluate (Strict 1 "tag" bad) >> print False) (\(Fault i) -> print i)
