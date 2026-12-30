module LiteralChunks where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

block :: String -> String
block suffix = concat ["a","b","", "\0", "\x1f680", "\x3bb", "?", "?", "/", "\"", "\\", "\n"] ++ suffix

-- Once any element or the outer tail is unknown, ordinary concat still
-- decides how far to demand the spine and whether to enter later chunks.
prefix :: [String] -> String
prefix rest = concat ("ab":"cd":rest)

main = do
  let broken = throw (Fault 41) :: [String]
  print (map fromEnum (block "end"))
  print (map fromEnum (take 8 (block undefined)))
  print (prefix ["ef"],take 4 (prefix broken))
  catch (evaluate (length (prefix broken)) >>= print) (\(Fault n) -> print n)
  print (take 2 (concat ["ab",undefined,"cd"]))
  print (concat [""],concat ["a","","b"],concat ["line", "\n", "line"])
  print (concat [[1,2],[3],[4,5::Int]])
  let concat _ = "local"
  print (concat ["a","b"])
