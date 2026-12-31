module Main where

import qualified Data.ByteString as B
import qualified Data.Text as T
import qualified Data.Text.Encoding as E
import Data.List (foldl')

-- Keep a source for two different consumers. Check the accepted readings
-- and compute a rolling checksum of the printable bytes of the report.
values :: Int -> Int -> [Int]
values 0 _ = []
values n k = let x = (n + k*13) `rem` 1009 in x : values (n-1) x

amount :: Int -> [Int] -> Int
amount limit xs = sum (map (\x -> x*7-limit) (filter (>limit) xs))

checksum :: B.ByteString -> Int
checksum b = foldl' (\a x -> (a*37+x) `rem` 1000003) 7
                    (map fromEnum (filter (>32) (B.unpack b)))

main = do
  c <- getChar
  let n = fromEnum c
      xs = values (n*450) n
      bytes = E.encodeUtf8 (T.pack (concat (replicate (n*25) (c:" total: 23 units\n"))))
  print (amount n xs,amount (n*3) xs,checksum bytes)
