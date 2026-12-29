module WhileScans where

import Control.Exception
import qualified Data.ByteString as B
import qualified Data.Text as T

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe n = catch (evaluate n >>= print) (\(Fault i) -> print i)

width :: (Int -> Bool) -> [Int] -> Int
width p xs = length (takeWhile p xs)

main = do
  let bad = throw (Fault 17) :: Int
      broken = throw (Fault 19) :: [Int]
      xs = 1 : 2 : 3 : broken
      large i = length (reverse [1..i]) < 75
      loop = 1 : loop :: [Int]
  observe (width undefined [])
  observe (width (const False) (bad:broken))
  observe (width (const True) [bad,bad])
  observe (width (<3) xs)
  observe (width (<4) xs)
  observe (width large [1..])
  observe (head (dropWhile large [1..]))
  observe (head (dropWhile (<3) xs))
  observe (head (takeWhile (>0) (3:broken)))
  observe (head (dropWhile (const False) (bad:broken)))
  print (take 4 (takeWhile (>0) loop),dropWhile undefined ([]::[Int]))
  let bytes = B.drop 1 (B.pack [0,200,255,14,100])
      text = T.pack "\x3bb\x1f680\0!"
  print (length (takeWhile (>100) (B.unpack bytes)))
  print (length (takeWhile (/='\0') (T.unpack text)))
  print (length (takeWhile undefined (T.unpack T.empty)))
  let takeWhile _ _ = [7::Int]
      dropWhile _ _ = [9::Int]
  print (length (takeWhile undefined broken),dropWhile undefined broken)
