module RangeRuns where

check :: [Int] -> IO ()
check xs = do
  let ys = drop 12 xs
  print (length xs,take 5 ys,take 4 (reverse xs),take 4 ys)

main = do
  let hi = maxBound :: Int
      lo = minBound :: Int
      edge = 2305843009213693952 :: Int
  mapM_ (\n -> check [0..n]) [0,1,15,16,17,18,31,32,33,34,65]
  check [10000,9993..(-20000)]
  check [(-82),(-78)..87]
  check [edge-21..edge+3]
  check [5-edge,2-edge..(-90)-edge]
  check [hi-60,hi-57..hi]
  check [lo+33,lo+31..lo]
  print (take 39 [7,7..7::Int],take 20 [hi,hi..])
  print (take 5 [hi-2..],take 4 [lo+2,lo+1..])
  print (take 3 [lo,hi..hi],take 3 [hi,lo..lo])
  print (map fromEnum (take 25 ['\x10ffef'..]))
  print (map fromEnum ['\x30','\x2e'..'\0'])
