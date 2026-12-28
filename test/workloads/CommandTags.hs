module Main where

-- Decode a stream of commands. Both the command and its argument
-- determine the update, and unknown commands leave the state alone.
update :: Int -> String -> Int -> Int
update x "counter.increment" n = x+n
update x "counter.decrement" n = x-n
update x "counter.reset" _ = 0
update x "counter.limit" n | x > n = n
update x "counter.scale" n = x*n
update x "counter.negate" _ = negate x
update x _ _ = x

run :: Int -> [String] -> Int -> Int
run 0 _ x = x
run n (s:ss) x = let y = update x s (n `rem` 31) in y `seq` run (n-1) ss y

main = do
  c <- getChar
  let ops = words ("counter.increment counter.limit counter.scale counter.decrement "
                   ++ "counter.negate counter.increment counter." ++ [c])
  print (run (fromEnum c * 600) (cycle ops) 1)
