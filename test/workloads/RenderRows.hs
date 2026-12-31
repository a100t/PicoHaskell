module Main where

-- Measure the width of short rendered rows and the size of their UTF-8
-- labels, including a longer label every so often.
import qualified Data.Text as T
import qualified Data.Text.Encoding as E
import qualified Data.ByteString as B

width :: Int -> String -> Int
width n label = length (show (n,label,n `rem` 7 == 0)) + B.length (E.encodeUtf8 (T.pack label))

run :: Int -> String -> Int -> Int
run 0 _ acc = acc
run n suffix acc =
  let label = if n `rem` 53 == 0 then replicate 100 'x' else "zone-" ++ suffix
      next = acc + width n label
  in next `seq` run (n-1) suffix next

main = do
  c <- getChar
  print (run (fromEnum c*220) [c,'\x3bb'] 0)
