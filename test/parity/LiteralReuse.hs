module LiteralReuse where

label :: Int -> String
label i = case i `rem` 5 of
  0 -> "aB"
  1 -> "b!"
  2 -> "\0\x1f680\x3bb"
  3 -> "aB\0"
  _ -> "aB"

main = do
  let rows = map label [0..4000]
      early = take 5 rows
      later = drop 3995 rows
  print (map length early,sum (map length rows))
  print (map (map fromEnum) early == map (map fromEnum) (take 5 later))
  print (map (map fromEnum) later)
  let join s = "aB" ++ s
  print (join "a",join "b",take 2 (join undefined))
