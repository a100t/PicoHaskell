module StringPatterns where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

classify :: String -> Int
classify "" = 0
classify "ab" = 1
classify "abc" = 2
classify "a\0\x3bb\x1f680" = 3
classify "\"??/\\\t\n" = 4
classify ('a':_) = 5
classify _ = 6

-- Matching the literal must stop before a mismatching tail or the
-- first excess character. A matching prefix still needs its final [].
exact :: String -> Int
exact "ab" = 1
exact _ = 0

-- Compare only after the first argument matches. A rejected guard can
-- collect and the next row must still see the original string and value.
route :: Bool -> (String,Int) -> Int
route False _ = 7
route True ("ready",x) | last (reverse [1..x]) > 1 = 8
route True (s@"ready",x) = length s + x
route True (s,_) = length s

skip :: (String,Int) -> Int
skip ~("lazy",_) = 12

main = do
  let broken = throw (Fault 41) :: String
      bad = throw (Fault 52) :: Char
      input = map head ["r","e","a","d","y"]
  print (map classify ["","a","ab","abc","abcd","a\0\x3bb\x1f680","\"??/\\\t\n","z"])
  observe (exact ('z':broken))
  observe (exact ('a':'z':broken))
  observe (exact ('a':'b':bad:broken))
  observe (exact ('a':'b':broken))
  observe (exact ('a':bad:broken))
  observe (exact (cycle "ab"))
  observe (classify broken)
  observe (route False undefined)
  observe (route True (input,3000))
  observe (route True ("read",undefined))
  observe (skip undefined)
  print (case [input] of { ["ready"] -> True; _ -> False })
  print [x | ("hit",x) <- [("hit",1),("hit!",2),("hit",3::Int)]]
