module ListSearch where

import Control.Exception
import qualified Data.List as L

data Fault = Fault Int deriving Show
instance Exception Fault

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

data Key = Key Int Int
instance Eq Key where
  Key i _ == Key j _ = i `mod` 7 == j `mod` 7

via :: Eq k => k -> [(k,Int)] -> Maybe Int
via k xs = lookup k xs

-- An immediate case may reuse the matching input cell. A failed guard
-- must try the next arm on the same hit, not continue the search.
classify :: Int -> [(Int,Maybe Int)] -> Int
classify k xs = case L.lookup k xs of
  Just (Just v) | v > 10 -> v
  Just (Just v) -> 100 + v
  Just Nothing -> 5
  Nothing -> -1

present :: Int -> [(Int,Int)] -> Int
present k xs = case lookup k xs of
  Nothing -> 0
  Just _ -> 1

-- An alias for the whole result must still denote the original Maybe.
escape :: Int -> [(Int,Int)] -> Maybe Int
escape k xs = case lookup k xs of
  Nothing -> Just 90
  hit@(Just _) -> hit

member :: Int -> [Int] -> Int
member n xs = if n `elem` xs then 1 else 0

many :: String -> Bool
many key = key `notElem` ["a","b","c","d","e","f","g","h","i","j","k","l","m","n","o","p","q"]

main = do
  let bad = throw (Fault 11) :: Int
      broken = throw (Fault 22) :: [(Int,Int)]
      entries = (1,bad):(4,7):(4,bad):broken
      keys = [1,2,3,4] ++ throw (Fault 33) :: [Int]
  observe (present bad [])
  observe (present 1 entries)
  observe (present 2 entries)
  observe (present 4 (throw (Fault 44):entries))
  observe (present 2 ((bad,1):[]))
  observe (member bad [])
  observe (member 4 keys)
  observe (member 5 keys)
  observe (member 2 [bad,2])
  print (escape 4 entries,escape 8 [],lookup 4 entries)
  print (map many ["a","i","q","z","abc"])
  let nested = [(1,Just 2),(1,Just 15),(2,Nothing),(3,Just 20)]
  print (map (\k -> classify k nested) [1,2,3,4])
  let k = Key 9 bad
      choices = [(Key 1 5,bad),(Key 2 bad,7),(Key 9 0,4)]
  print (lookup k choices,via k choices,k `elem` map fst choices,k `notElem` [Key 2 0])
  let large = map (\n -> (show n,n*3)) [1..1800::Int]
      partial = lookup "1799"
  print (lookup "1799" large,partial large,lookup "no" large)
  let ring = [1,2,3::Int] ++ ring
  print (3 `elem` ring,2 `notElem` ring,lookup 2 (zip ring [11..] :: [(Int,Int)]))
  let nan = 0 / 0 :: Double
  print (nan `elem` [nan],nan `notElem` [nan],lookup nan [(nan,3::Int)])
  print (lookup (10^50 :: Integer) [(10^50,True)],lookup '\x1f680' [('a',False),('\x1f680',True)])
  let lookup _ _ = Just (81::Int)
      elem _ _ = False
  print (lookup bad broken,elem 1 [1::Int])
