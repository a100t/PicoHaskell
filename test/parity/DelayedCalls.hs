module DelayedCalls where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault

-- The result of a delayed binary application may be a function.
postpone f a b = (f a b, f b a)
partial x y z = x*100 + y*10 + z
choose x = if x < 0 then const x else (+) x

step :: Int -> Int -> Int -> Int
step k x rest | x == k = x
              | otherwise = x + rest

observe :: Int -> IO ()
observe n = catch (evaluate n >>= print) (\(Fault i) -> print i)

main = do
  let (f,g) = postpone partial 4 5
      bad = throw (Fault 71) :: Int
      held = postpone choose (-2) bad
  print (f 1,g 2,f 3)
  print (postpone (partial 2) 5 6)
  observe (fst held)
  observe (snd held)
  print (length (reverse [1..5000::Int]))
  observe (snd held)
  print (foldr (step 33) bad [1..])
  print (foldr const bad (42:undefined))
  print (foldr (\x rest -> if x == 3 then [x] else x:rest) [] [1..8::Int])
