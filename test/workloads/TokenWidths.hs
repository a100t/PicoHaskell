module Main where

import qualified Data.ByteString as B
import qualified Data.Text as T
import qualified Data.Text.Encoding as E

-- Start a token scan at different offsets of a packed log. Separately
-- read a shared list of records, keeping each first non-padding character.
width :: B.ByteString -> Int
width bytes = length (takeWhile (>32) (B.unpack bytes))

measure :: B.ByteString -> Int -> Int -> Int
measure _ 0 acc = acc
measure bytes i acc =
  let part = B.take 256 (B.drop (i*17 `mod` B.length bytes) bytes)
      v = acc + width part
  in v `seq` measure bytes (i-1) v

score :: [String] -> Int -> Int
score [] acc = acc
score (s:ss) acc =
  let field = dropWhile (==' ') s
      v = acc + length (takeWhile (/=':') field) + fromEnum (head field)
  in v `seq` score ss v

main = do
  c <- getChar
  let n = fromEnum c
      record = "    event." ++ [c] ++ ": sensor.reading status=valid\n"
      logBytes = E.encodeUtf8 (T.pack (concat (replicate 90 record)))
  print (measure logBytes (n*55) 0,score (replicate (n*80) record) 0)
