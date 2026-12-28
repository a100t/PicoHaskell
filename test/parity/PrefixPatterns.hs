module PrefixPatterns where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

prefix :: String -> Int
prefix ('a':'b':_) = 1
prefix _ = 0

tag :: String -> Int
tag whole@('a':'b':rest) | length (reverse (replicate 1000 rest)) < 1 = length whole
tag s@('a':'b':rest) = length s + length rest
tag ['a','c'] = 17
tag ('a':'c':'d':x:_) = fromEnum x
tag ('a':'d':more@('x':_)) = length more
tag _ = -1

suffix :: (String,Int) -> Int
suffix ('\0':'\x3bb':'\x1f680':s,x) = length s + x
suffix (_,_) = 0

main = do
  let broken = throw (Fault 41) :: String
      bad = throw (Fault 52) :: Char
  observe (prefix ('x':broken))
  observe (prefix ('a':broken))
  observe (prefix ('a':bad:broken))
  observe (prefix ('a':'b':broken))
  observe (prefix (cycle "ab"))
  observe (tag (map head ["a","b","c","d"]))
  observe (suffix (map head ["\0","\x3bb","\x1f680","q"],9))
  observe (suffix ("\0x",throw (Fault 63)))
  print (map tag ["","a","ab","ac","acd","acdz","adx!","other"])
