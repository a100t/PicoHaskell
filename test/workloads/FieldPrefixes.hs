module Main where

-- Strip a namespace and score the part of each field after the prefix.
weight :: String -> Int
weight ('u':'s':'e':'r':'.':s) = length s
weight ('s':'y':'s':'.':s) = 2 * length s
weight ('s':'e':'s':'s':'i':'o':'n':'.':s) = 3 * length s
weight _ = 0

sumFields :: Int -> [String] -> Int -> Int
sumFields 0 _ n = n
sumFields k (x:xs) n = let m = n + weight x in m `seq` sumFields (k-1) xs m

main = do
  c <- getChar
  let fields = words ("user.id sys.node session.name unknown sys." ++ [c] ++ " user.time")
  print (sumFields (fromEnum c * 900) (cycle fields) 0)
