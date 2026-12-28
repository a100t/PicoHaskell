module BranchExits where

import Control.Exception

data Fault = Fault Int deriving Show
instance Exception Fault
data Input = Done Int | Pick Bool Int Int | Try (Maybe Int)

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n) -> print n)

-- A failed trial or a failed guard must resume the next row. Only
-- successful rows deliver a result to the surrounding strict binding.
joined :: Input -> Int -> Int
joined item n =
  let v = case item of
        Try m | Just k <- m, k > 0 -> k+n
        Try _ -> n
        Pick yes x y -> if yes then x else if n < 0 then y else n
        Done x -> x
  in v `seq` (v*3 - n)

-- A tail jump in just one branch must keep its target even when the
-- last branch only returns a value. This loop captures its callback.
walk :: (Int -> Int) -> Int -> Int
walk f n = go n 0
  where
    go i a | i > 0 = if i `rem` 3 == 0
                      then let b = f a in b `seq` go (i-1) b
                      else go (i-1) a
           | otherwise = a

-- Tail calls may deliver a partial application, or transfer through a
-- closure selected by a pattern. Keep the other argument lazy.
choose :: Input -> Int -> Int
choose (Try x) | Just a <- x, a > 0 = (+) a
choose (Pick True x _) = const x
choose _ = id

pick :: Bool -> [Int] -> (Int,String,[Int])
pick b xs =
  let r = if b then (head xs,"head",xs) else (last xs,"tail",reverse xs)
  in r `seq` r

main = do
  let bad = throw (Fault 91) :: Int
      inputs = [Done 2,Pick True 3 bad,Pick False bad 5,Try Nothing,Try (Just (-2)),Try (Just 7)]
  print (map (\x -> joined x 4) inputs)
  print (map (\x -> choose x 9) inputs)
  observe (joined (Pick False 0 bad) (-1))
  observe (choose (Pick True 8 bad) bad)
  print (walk (\x -> x+2) 120000)
  let xs = reverse [1..5000::Int]
  print (map (\b -> case pick b xs of (v,s,ys) -> (v,s,take 2 ys)) [False,True])
