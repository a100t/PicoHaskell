module BufferUnwind where

import Control.Exception
import qualified Data.ByteString as B
import qualified Data.Text as T

data Fault = Fault Int deriving Show
instance Exception Fault

recover :: Fault -> IO Int
recover (Fault code) = return code

-- Raise while a rendering buffer already holds an outer tuple and a
-- long prefix, including cases where an inner conversion is interrupted.
attempt :: Int -> IO Int
attempt n = do
  let prefix = replicate (300+n) 'x'
      broken = prefix ++ throw (Fault n)
      value = case n `rem` 5 of
        0 -> length (show (prefix, [broken]))
        1 -> T.length (T.pack broken)
        2 -> B.length (B.pack (replicate (400+n) 65 ++ throw (Fault n)))
        3 -> T.length (T.concat [T.pack prefix,throw (Fault n)])
        _ -> length (show (prefix, T.length (T.pack broken)))
  catch (evaluate value) recover

main = do
  results <- mapM attempt [1..50]
  print (sum results)
  let text = T.pack "\0\x3bb\x1f680"
  print (T.length text, B.length (B.pack [0,255]), map fromEnum (T.unpack text))
  print [length (show (n,replicate n 'q')) | n <- [0,1,57,58,59,60,63,64,65,128,511::Int]]
