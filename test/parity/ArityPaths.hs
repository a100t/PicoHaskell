module ArityPaths where

-- Register moves include a repeated pointer, a boxed value and a delayed
-- argument. A tail jump rotates the live values without overwriting them.
rotate :: Int -> String -> String -> String -> String -> String -> String -> String -> [String]
rotate 0 a b c d e f g = [a,b,c,d,e,f,g]
rotate k a b c d e f g = rotate (k-1) b c d e f g a

nine a b c d e f g h i = [i,h,g,f,e,d,c,b,a]
pass f a b = f a 2 3 4 b b 7 8 9

main = do
  let s = reverse (take 30 (cycle "item"))
      turns = rotate 70002 s "two" "three" s "five" "six" (take 4 s)
      top = 9223372036854775807 :: Int
  print turns
  print (pass nine top (length (concat turns)))
  print (take 3 (pass nine (undefined::Int) undefined))
  print (map (\k -> head (rotate k "a" "b" "c" "d" "e" "f" s)) [1..8])
