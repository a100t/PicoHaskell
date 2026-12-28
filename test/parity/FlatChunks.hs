module FlatChunks where
import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

choose :: Int -> Int -> [Int]
choose k n | n `rem` k /= 0 = []
           | otherwise = [n,n+1]

flatten :: (Int -> [Int]) -> [Int] -> [Int]
flatten f xs = concat (map f xs)

main = do
  let broken = throw (Fault 41) :: [Int]
      bad = throw (Fault 52) :: Int
      pieces = [[],[],[bad,8],[],broken]
      shared = concat pieces
      sparse = flatten (choose 997) [1..]
  observe (shared !! 1)
  observe (head shared)
  observe (shared !! 2)
  observe (head (concatMap (const [3]) (bad:broken)))
  observe (head (flatten (const [4]) (bad:broken)))
  observe (head (concat (repeat [bad])))
  observe (head (concat [[],broken,[7]]))
  observe (last (concat (replicate 20000 [] ++ [[7]])))
  print (take 6 sparse,take 3 sparse)
  print (take 9 (concat [[],[1..],broken]))
  print (concatMap undefined ([]::[Int]) :: [Int])
  print (length (flatten (choose 33) [1..5000]))
  print (concat (map (\x -> [x,0,x]) [1..4::Int]))
