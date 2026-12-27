module ListSlices where

import Control.Exception
import qualified Data.List as L

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault i) -> print i)

-- The limit must be inspected before the input. The heads need not be
-- entered even when the whole prefix spine is demanded.
width :: Int -> [Int] -> Int
width n xs = length (take n xs)

end :: Int -> [Int] -> Int
end n xs = last (take n xs)

mappedWidth :: Int -> (Int -> Int) -> [Int] -> Int
mappedWidth n f xs = length (take n (map f xs))

slice :: [Int] -> Int -> IO ()
slice xs n = do
  let (front,back) = splitAt n xs
      f = L.take n
      g = L.drop n
  print (length front,length back,width n xs,front ++ back == xs)
  print (take 3 (reverse (f xs)),take 3 (g xs))

main = do
  let xs = reverse [1..65::Int]
      bad = throw (Fault 41) :: Int
      broken = throw (Fault 42) :: [Int]
      prefix = bad : 7 : broken
  mapM_ (slice xs) [minBound,-1,0,1,15,16,17,31,32,33,64,65,66,maxBound]
  observe (width 0 broken)
  observe (width (-7) broken)
  observe (width bad [])
  observe (width 2 prefix)
  observe (width 3 prefix)
  observe (end 2 prefix)
  observe (end 3 prefix)
  observe (last [bad,13])
  observe (last (bad : broken))
  observe (head (drop 1 prefix))
  observe (head (drop 2 prefix))
  observe (head (L.take 1 (7:broken)))
  observe (head (take bad [bad]))
  observe (const 5 (drop bad broken))
  observe (mappedWidth 10000 (const bad) [1..])
  observe (mappedWidth 0 undefined broken)
  observe (mappedWidth 3 undefined prefix)
  let ring = 3 : 5 : 7 : ring
  print (take 40 (drop 5001 ring),take 4 (take maxBound ring) :: [Int])
  print (map (\f -> f xs) [take 2,drop 63],map fromEnum (L.take 4 "\0\x3bb\x1f680xyz"))
  let take _ _ = [1,2] :: [Int]
      drop _ _ = [3] :: [Int]
      last _ = 4 :: Int
  print (length (take 0 broken),drop 2 broken,last broken)
