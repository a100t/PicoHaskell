module Uhs.Base where
import Prelude hiding (take,drop,last)

-- Even the entry module's name can coincide with the embedded library.
-- These functions deliberately have the same arities as the library ones.
take :: Int -> [Int] -> [Int]
take n _ = [n,10]

drop :: Int -> [Int] -> [Int]
drop _ xs = 11:xs

last :: [Int] -> Int
last _ = 12

main = print (take 0 [3],drop 1 [4],last [5],length (take 1 [6]),last (take 1 [7]))
