module ShortScans where

import Control.Exception
import qualified Data.ByteString as B
import qualified Data.Text as T
import qualified Data.List as L

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Bool -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

over :: Int -> Int -> Bool
over n x = x > n

check :: (Int -> Bool) -> [Int] -> IO ()
check p xs = do
  observe (L.any p xs)
  observe (L.all p xs)
  observe (or (map p xs))
  observe (and (map p xs))
  observe (null (filter p xs))

generic :: Foldable t => t Int -> Bool
generic xs = all (over 0) xs

main = do
  let broken = throw (Fault 32) :: [Int]
      bad = throw (Fault 43) :: Int
      fails x = if x == 4 then throw (Fault 54) else x > 0
      s = T.pack "\0\x3bb\x1f680!"
      bytes = B.drop 1 (B.pack [33,0,255,3])
  check undefined []
  check (const True) [bad]
  check (const False) [bad]
  check (over 3) (7:broken)
  check (over 3) (2:broken)
  check fails [7,4]
  check fails [0,4]
  check (over 5) [bad]
  check (\x -> length (reverse [1..x]) > 80) [1..110]
  observe (any (over 7) [1..])
  observe (all (<3) [1..])
  observe (any (== '\x1f680') (T.unpack s))
  observe (all (/= '\0') (T.unpack s))
  observe (or (map (==255) (B.unpack bytes)))
  observe (and (map (<250) (B.unpack bytes)))
  observe (any undefined (T.unpack T.empty))
  observe (all undefined (B.unpack B.empty))
  print (generic Nothing,generic (Just (-2)),generic [1..5])
  let any _ _ = False
      all _ _ = True
  print (any undefined broken,all undefined broken)
