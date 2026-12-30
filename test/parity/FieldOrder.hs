module FieldOrder where

-- Leave an ignored field between two references to the same moving
-- list. A later update enters the list after the enclosing record moved.
data Frame = Frame Int String Int [Int] Int [Int] Char Int

make :: Int -> [Int] -> Frame
make n xs = Frame n "field" 9223372036854775807 xs undefined xs '\x1f680' (n+1)

extract :: Frame -> (Int,String,Int,Int,Int,Char,Int)
extract (Frame a b c d _ f g h) = (a,b,c,head d,last f,g,h)

-- Both the returned function and its eight captured values escape.
keep :: Int -> Int -> Int -> Int -> Int -> Int -> Int -> Int -> Bool -> [Int]
keep a b c d e f g h = if a < b then (\x -> if x then [a,c,e,g,b,d,f,h] else [h,g,f,e])
                       else (\_ -> [a])

main = do
  let xs = reverse [1..5000::Int]
      items = map (\i -> make i xs) [1..3000]
      k = keep 1 2 3 4 5 6 7 (head xs)
  print (extract (last items))
  print (extract (head items))
  print (k False,k True)
  print (1,2,3,4,5,6,7,8,9::Int)
