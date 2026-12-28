module SharedFailures where

import Control.Exception

data Fault = Fault Int String deriving Show
instance Exception Fault

-- After the first catch, the static thunk must keep the failure alive,
-- including the payload that the first handler did not inspect.
failed :: Int
failed = throw (Fault 37 (reverse "daolyap"))

observe :: Int -> IO ()
observe x = catch (evaluate x >>= print) (\(Fault n msg) -> print (n,msg))

churn :: Int -> IO ()
churn n = print (take 3 (reverse [1..n]))

main = do
  catch (evaluate failed >>= print) (\(Fault n _) -> print n)
  churn 5000
  observe failed
  churn 8000
  observe (1 + failed)
